"""Interaction tests with an isolated native-API stand-in. Run: python tests/ui_smoke.py."""
from pathlib import Path
from playwright.sync_api import sync_playwright

ROOT = Path(__file__).resolve().parents[1]
web = ROOT / "src/webui"
html = (web / "index.html").read_text(encoding="utf-8").replace(
    "/* WINLINK_I18N */", (web / "i18n.js").read_text(encoding="utf-8"))

with sync_playwright() as p:
    browser = p.chromium.launch()
    page = browser.new_page(viewport={"width": 1040, "height": 900})
    errors = []
    page.on("pageerror", lambda error: errors.append(str(error)))
    page.set_content(html)
    page.wait_for_function("state !== null")
    page.evaluate("""() => {
      clearInterval(sampleTimer);
      window.calls = [];
      window.pywebview = {api: {
        set_language: async (...args) => { calls.push(['language', ...args]); return true; },
        kvm_input_speed: async (...args) => { calls.push(['speed', ...args]); return true; },
        kvm_scroll_inertia: async (...args) => { calls.push(['inertia', ...args]); return true; },
        kvm_reset_input_speed: async (...args) => { calls.push(['reset', ...args]); return true; }
      }};
      window.pywebview.api.kvm_shortcut_mode = async (...args) => { calls.push(['mode', ...args]); return true; };
      window.pywebview.api.kvm_edge_resistance = async (...args) => { calls.push(['edge', ...args]); return true; };
      window.pywebview.api.kvm_pinch_zoom = async (...args) => { calls.push(['pinch', ...args]); return true; };
      state.devices[0].name = 'Settings';
      state.kvm.computers[0].name = 'Settings';
      state.clipboard.history[0].preview = 'Share sound';
      render(state);
    }""")
    page.evaluate("go('settings')")
    page.locator("#language-choice").select_option("zh-CN")
    page.wait_for_function("document.documentElement.lang === 'zh-CN'")
    assert page.locator("#language-settings").inner_text().find("界面语言") >= 0
    assert page.locator("#nav").inner_text().find("设置") >= 0
    assert page.locator(".device .name [data-user-content]").first.text_content() == "Settings"
    assert page.locator("#clip-history [data-user-content]").first.text_content() == "Share sound"
    page.evaluate("go('devices')")
    page.locator('[data-act="kvm_shortcut_mode"][data-v="windows"]').click()
    page.wait_for_function("!savingShortcut")
    assert page.evaluate("calls.at(-1)") == ["mode", "windows"]
    assert "Option+Tab" in page.locator("#kvm").inner_text()
    page.locator('[data-act="kvm_shortcut_mode"][data-v="mac"]').click()
    page.wait_for_function("!savingShortcut")
    assert page.evaluate("calls.at(-1)") == ["mode", "mac"]
    assert "波浪号" in page.locator("#kvm").inner_text()
    edge = page.locator('input[data-edge]')
    assert edge.count() == 1 and edge.input_value() == "60"
    assert edge.get_attribute("aria-label") == "屏幕边缘阻尼"
    before_edge = len(page.evaluate("calls"))
    edge.evaluate("el => {el.focus();el.value='120';el.dispatchEvent(new Event('input',{bubbles:true}));}")
    assert edge.locator("xpath=following-sibling::output").inner_text() == "120 px"
    assert len(page.evaluate("calls")) == before_edge
    edge.dispatch_event("change")
    page.wait_for_function("!savingInput")
    assert page.evaluate("calls.at(-1)") == ["edge", 120]
    assert page.locator('input[data-edge]').input_value() == "120"
    slider = page.locator('input[data-speed="pointer"][data-id="1"]')
    assert slider.count() == 1 and slider.is_enabled()
    assert slider.get_attribute("aria-label").startswith("指针速度")
    before = len(page.evaluate("calls"))
    slider.evaluate("el => { el.focus(); el.value = '0.55'; el.dispatchEvent(new Event('input', {bubbles:true})); }")
    assert slider.locator("xpath=following-sibling::output").inner_text() == "0.55×"
    assert len(page.evaluate("calls")) == before, "Dragging must not restart the engine on every input event"
    slider.dispatch_event("change")
    page.wait_for_function("!savingInput")
    assert page.evaluate("calls.at(-1)") == ["speed", "1", "pointer", 0.55]
    assert page.locator('input[data-speed="pointer"][data-id="2"]').input_value() == "1"
    scroll = page.locator('input[data-speed="scroll"][data-id="1"]')
    scroll.evaluate("el => {el.value='1.75';el.dispatchEvent(new Event('change',{bubbles:true}));}")
    page.wait_for_function("!savingInput")
    assert page.evaluate("calls.at(-1)") == ["speed", "1", "scroll", 1.75]
    page.locator('input[data-inertia][data-id="1"]').uncheck()
    page.wait_for_function("!savingInput")
    assert page.evaluate("calls.at(-1)") == ["inertia", "1", False]
    page.locator('input[data-pinch][data-id="1"]').uncheck()
    page.wait_for_function("!savingInput")
    assert page.evaluate("calls.at(-1)") == ["pinch", "1", False]
    page.locator('[data-act="kvm_reset_input_speed"][data-id="1"]').click()
    page.wait_for_function("!savingInput")
    assert page.evaluate("calls.at(-1)") == ["reset", "1"]
    assert page.locator('input[data-speed="pointer"][data-id="1"]').input_value() == "1"
    assert page.locator('input[data-inertia][data-id="1"]').is_checked()
    assert page.locator('input[data-pinch][data-id="1"]').is_checked()
    page.evaluate("() => { window.pywebview.api.kvm_input_speed = () => new Promise(resolve => { window.finishSave = resolve; }); }")
    page.locator('input[data-speed="pointer"][data-id="1"]').evaluate(
        "el => {el.value='1.25';el.dispatchEvent(new Event('change',{bubbles:true}));}")
    page.evaluate("render(state)")
    assert page.locator('input[data-speed]:enabled').count() == 0, "Background redraw must not re-enable an unfinished save"
    page.evaluate("finishSave(true)")
    page.wait_for_function("!savingInput")
    assert page.locator('input[data-speed="pointer"][data-id="1"]').input_value() == "1.25"
    # A failed save restores authoritative values and reports failure rather than pretending success.
    page.evaluate("() => { window.pywebview.api.kvm_input_speed = async () => null; }")
    page.locator('input[data-speed="pointer"][data-id="1"]').evaluate(
        "el => {el.value='2';el.dispatchEvent(new Event('change',{bubbles:true}));}")
    page.wait_for_function("!savingInput")
    assert page.locator('input[data-speed="pointer"][data-id="1"]').input_value() == "1.25"
    assert "失败" in page.locator("#toast").text_content()
    page.evaluate("() => { window.pywebview.api.kvm_edge_resistance = async () => null; }")
    page.locator('input[data-edge]').evaluate("el => {el.value='200';el.dispatchEvent(new Event('change',{bubbles:true}));}")
    page.wait_for_function("!savingInput")
    assert page.locator('input[data-edge]').input_value() == "120"
    # Redraw and language switching are reversible; names and clipboard text are never translated.
    page.evaluate("render(state)")
    page.evaluate("go('settings')")
    page.locator("#language-choice").select_option("en")
    page.wait_for_function("document.documentElement.lang === 'en'")
    assert "Interface language" in page.locator("#language-settings").inner_text()
    assert "Your computers and phones running WinLink." in page.locator('[data-page="devices"] .head').inner_text()
    assert page.locator(".device .name [data-user-content]").first.text_content() == "Settings"
    # An ordinary Deskflow must never show apparently functional controls.
    page.evaluate("state.kvm.profiles_available=false; render(state); go('devices')")
    assert page.locator('input[data-speed]:enabled').count() == 0
    assert page.locator('input[data-edge]:enabled').count() == 0
    assert page.locator('input[data-inertia]:enabled').count() == 0
    assert page.locator('input[data-pinch]:enabled').count() == 0
    # Client-only mode has no sliders controlling the wrong machine.
    page.evaluate("state.kvm.share=false; state.kvm.role='client'; render(state)")
    assert page.locator('input[data-speed]').count() == 0
    assert page.locator('input[data-edge]').count() == 0
    assert not errors, errors
    browser.close()
print("UI checks passed: sliders, numeric feedback, per-device isolation, inertia, reset, save failure, languages and content preservation")
