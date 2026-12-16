"""Run with: python -m unittest discover -s tests -v (no desktop session required)."""
import copy
import json
import os
from pathlib import Path
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import Mock, patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "src"))
import kvm
import kvm_elevated


class Settings:
    def __init__(self, data=None):
        self.data = copy.deepcopy(data or {})
        self.saved = None

    def __setitem__(self, key, value):
        self.data[key] = value
        self.saved = json.loads(json.dumps(self.data))


class InputTests(unittest.TestCase):
    def setUp(self):
        self.folder = tempfile.TemporaryDirectory()
        self.addCleanup(self.folder.cleanup)
        self.settings = Settings()
        self.peers = {pid: SimpleNamespace(id=pid, name=name, os="windows", control=None)
                      for pid, name in [("a", "First PC"), ("b", "Second PC")]}
        self.node = SimpleNamespace(peers=self.peers, name="Mac", id="local", is_trusted=lambda pid: pid in self.peers)
        self.changed = Mock()
        with patch.object(kvm.Sharing, "_find"), patch.object(kvm.threading, "Thread"):
            self.sharing = kvm.Sharing(self.node, self.settings, self.folder.name, self.changed)
        self.sharing.profiles_available = True
        self.sharing.engine = Mock(running=True)

    def test_profile_survives_reload_and_is_per_device(self):
        self.sharing.set_input_speed("a", "pointer", 0.55)
        self.sharing.set_input_speed("a", "scroll", 1.75)
        self.sharing.set_scroll_inertia("a", False)
        self.sharing.set_input_speed("b", "pointer", 2.0)
        reloaded = Settings(self.settings.saved)
        self.assertEqual(reloaded.data["kvm"]["input_profiles"]["a"],
                         {"pointer": 0.55, "scroll": 1.75, "inertia": False})
        self.assertEqual(reloaded.data["kvm"]["input_profiles"]["b"]["pointer"], 2.0)

    def test_rejects_invalid_values_before_save(self):
        for value in [0, -1, 3.01, float("nan"), float("inf"), True, None, "bad"]:
            with self.subTest(value=value), self.assertRaises((ValueError, TypeError)):
                self.sharing.set_input_speed("a", "pointer", value)
        self.assertIsNone(self.settings.saved)

    def test_rejects_unknown_or_untrusted_device_and_field(self):
        for pid, kind in [("unknown", "pointer"), ("a", "environment")]:
            with self.assertRaises(ValueError):
                self.sharing.set_input_speed(pid, kind, 1.5)
        self.peers["a"].os = "mac"
        with self.assertRaises(ValueError):
            self.sharing.set_input_speed("a", "pointer", 1.5)

    def test_unsupported_engine_does_not_save_a_fake_setting(self):
        self.sharing.profiles_available = False
        with self.assertRaises(ValueError):
            self.sharing.set_input_speed("a", "scroll", 0.5)
        self.assertIsNone(self.settings.saved)

    def test_reset_affects_only_selected_device(self):
        self.sharing.set_input_speed("a", "pointer", 0.5)
        self.sharing.set_input_speed("b", "scroll", 2)
        self.sharing.reset_input_speed("a")
        self.assertNotIn("a", self.settings.saved["kvm"]["input_profiles"])
        self.assertEqual(self.settings.saved["kvm"]["input_profiles"]["b"]["scroll"], 2)

    def test_server_applies_profiles_without_changing_local_computer(self):
        s = self.sharing
        s._sync_phones = Mock()
        s._expose = Mock()
        s.conf.update(share=True, grid={"a": [1, 0], "b": [-1, 0]})
        s.clients = {pid: {"screen": kvm.screen_name(p.name, p.id), "fp": "a" * 64}
                     for pid, p in self.peers.items()}
        s.role = "server"
        s.set_input_speed("a", "pointer", 0.5)
        first = copy.deepcopy(s.engine.input_profiles)
        self.assertNotIn(s.me(), first)
        self.assertEqual(first[s.clients["a"]["screen"]]["pointer"], 0.5)
        self.assertEqual(first[s.clients["b"]["screen"]]["pointer"], 1)
        self.assertEqual(first[s.clients["a"]["screen"]]["scroll"], 1)
        s.engine.start.assert_called_once_with("server")
        s.set_input_speed("a", "pointer", 0.5)
        s.engine.start.assert_called_once()
        s.set_scroll_inertia("a", False)
        self.assertFalse(s.engine.input_profiles[s.clients["a"]["screen"]]["inertia"])

    def test_edge_distance_restarts_server_once_and_preserves_profiles(self):
        s = self.sharing
        s._sync_phones = Mock()
        s._expose = Mock()
        s.conf.update(share=True, grid={"a": [1, 0]})
        s.clients = {"a": {"screen": "pc-a", "fp": "a" * 64}}
        s.role = "server"
        s.set_edge_resistance(120)
        self.assertEqual(s.engine.edge_distance, 120)
        s.engine.start.assert_called_once_with("server")
        s.set_edge_resistance(120)
        s.engine.start.assert_called_once()
        s.set_edge_resistance(0)
        self.assertEqual(s.engine.edge_distance, 0)
        self.assertEqual(s.engine.start.call_count, 2)
        self.assertEqual(s.engine.input_profiles["pc-a"]["pointer"], 1)

    def test_environment_is_scoped_to_server_process(self):
        with patch.dict(os.environ, {kvm.PROFILE_ENV: "inherited-invalid-value"}):
            server = kvm.input_environment("server", {"pc": {"pointer": 0.5, "scroll": 2}})
            client = kvm.input_environment("client", {})
            self.assertEqual(json.loads(server[kvm.PROFILE_ENV])["pc"]["pointer"], 0.5)
            self.assertNotIn(kvm.PROFILE_ENV, client)
            self.assertEqual(os.environ[kvm.PROFILE_ENV], "inherited-invalid-value")

    def test_admin_boundary_discards_malformed_profiles(self):
        result = kvm.input_profiles({"pc": {"pointer": 2, "scroll": 0.5, "inertia": False},
                                     "bad\nname": {}, "nan": {"pointer": float("nan")}, "object": "bad"})
        self.assertEqual(result, {"pc": {"pointer": 2, "scroll": 0.5, "inertia": False, "command_switch": False,
                                         "mac_input": False, "pinch_zoom": True}})

    def test_pinch_switch_persists_and_resets_with_device(self):
        self.sharing.set_pinch_zoom("a", False)
        self.sharing.set_input_speed("a", "scroll", 0.5)
        profile = Settings(self.settings.saved).data["kvm"]["input_profiles"]["a"]
        self.assertFalse(profile["pinch_zoom"])
        self.assertEqual(profile["scroll"], 0.5)
        self.sharing.reset_input_speed("a")
        self.assertNotIn("a", self.settings.saved["kvm"]["input_profiles"])
        with self.assertRaises(ValueError):
            self.sharing.set_pinch_zoom("a", "true")

    def test_command_switch_flag_is_explicit_and_validated(self):
        self.assertTrue(kvm.input_profiles({"pc": {"command_switch": True}})["pc"]["command_switch"])
        for value in ("true", 1, None, False):
            self.assertFalse(kvm.input_profiles({"pc": {"command_switch": value}})["pc"]["command_switch"])

    def test_shortcut_mode_persists_and_controls_server_mapping(self):
        s = self.sharing
        s._sync_phones = Mock()
        s._expose = Mock()
        s.conf.update(share=True, grid={"a": [1, 0]})
        s.clients = {"a": {"screen": "pc-a", "fp": "a" * 64}}
        s.role = "server"
        with patch.object(kvm, "IS_MAC", True):
            s.set_swap_keys(True)
            self.assertTrue(s.engine.input_profiles["pc-a"]["mac_input"])
            self.assertTrue(s.engine.input_profiles["pc-a"]["pinch_zoom"])
            self.assertTrue(s.engine.input_profiles["pc-a"]["command_switch"])
            s.set_swap_keys(False)
            self.assertFalse(s.engine.input_profiles["pc-a"]["command_switch"])
            self.assertFalse(Settings(self.settings.saved).data["kvm"]["swap_keys"])
        with patch.object(kvm, "IS_MAC", False):
            s.set_swap_keys(True)
            self.assertFalse(s.engine.input_profiles["pc-a"]["command_switch"])
            self.assertFalse(s.engine.input_profiles["pc-a"]["mac_input"])

    def test_normal_engine_receives_profiles(self):
        engine = kvm.Engine("core", SimpleNamespace(settings="test.conf"), Mock())
        engine.input_profiles = {"pc": {"pointer": 0.75, "scroll": 2}}
        with patch.object(kvm, "IS_WIN", False), patch.object(kvm.subprocess, "Popen") as popen, \
                patch.object(kvm.threading, "Thread"):
            engine.start("server")
            env = popen.call_args.kwargs["env"]
            self.assertEqual(json.loads(env[kvm.PROFILE_ENV])["pc"]["scroll"], 2)
            self.assertEqual(env[kvm.EDGE_ENV], "0")

    def test_elevated_engine_passes_only_profile_payload(self):
        link = kvm_elevated.Link(Mock())
        link.sock = Mock()
        with patch.object(link, "open"), patch.object(kvm_elevated, "_send") as send:
            link.start("server", {"pc": {"pointer": 0.5}})
            self.assertEqual(send.call_args.args[1]["input_profiles"]["pc"]["pointer"], 0.5)

    def test_chinese_names_generate_ascii_engine_identifiers(self):
        self.assertEqual(kvm.screen_name("雨辰的 MacBook Air", "abcd1234"), "MacBook_Air-abcd")
        self.assertEqual(kvm.screen_name("电脑", "abcd1234"), "computer-abcd")

    def test_edge_distance_validation_persistence_and_environment(self):
        self.sharing.set_edge_resistance(120)
        self.assertEqual(Settings(self.settings.saved).data["kvm"]["edge_resistance"], 120)
        for value in (True, -1, 301, 2.5, float("nan"), "60", None):
            with self.assertRaises(ValueError):
                self.sharing.set_edge_resistance(value)
        with patch.dict(os.environ, {kvm.EDGE_ENV: "inherited"}):
            self.assertEqual(kvm.input_environment("server", {}, 120)[kvm.EDGE_ENV], "120")
            self.assertNotIn(kvm.EDGE_ENV, kvm.input_environment("client", {}, 120))
        self.sharing.profiles_available = False
        with self.assertRaises(ValueError):
            self.sharing.set_edge_resistance(0)

    def test_feature_detection(self):
        path = Path(self.folder.name) / "core"
        path.write_bytes(b"plain engine")
        self.assertFalse(kvm.supports_input_profiles(path))
        path.write_bytes(b"x" * (1024 * 1024 - 3) + kvm.PROFILE_ENV.encode())
        self.assertTrue(kvm.supports_input_profiles(path))


if __name__ == "__main__":
    unittest.main()
