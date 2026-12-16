"""Apply WinLink's input extension to an exact, clean Deskflow v1.27.0 checkout."""
from pathlib import Path
import shutil
import subprocess
import sys

source = Path(sys.argv[1]).resolve()
here = Path(__file__).resolve().parent
subprocess.run(["git", "-C", str(source), "apply", "--check", str(here / "input-profiles.patch")], check=True)
subprocess.run(["git", "-C", str(source), "apply", str(here / "input-profiles.patch")], check=True)
shutil.copy2(here / "WinLinkInputProfiles.h", source / "src/lib/server/WinLinkInputProfiles.h")
shutil.copy2(here / "WinLinkMacShortcuts.h", source / "src/lib/server/WinLinkMacShortcuts.h")
shutil.copy2(here / "WinLinkPinch.h", source / "src/lib/server/WinLinkPinch.h")
shutil.copy2(here / "WinLinkMacGesture.h", source / "src/lib/platform/WinLinkMacGesture.h")
shutil.copy2(here / "WinLinkEdgeResistance.h", source / "src/lib/server/WinLinkEdgeResistance.h")
print("Applied WinLink per-device pointer, scrolling and native momentum support")
