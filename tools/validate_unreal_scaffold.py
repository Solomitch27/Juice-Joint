#!/usr/bin/env python3
"""Static sanity checks for the JUICE JOINT CITY Unreal source scaffold.

This does not compile Unreal C++; it catches repository/configuration mistakes
that can be checked without an installed Unreal Engine toolchain.
"""
from pathlib import Path
import json
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
PROJECT = ROOT / "Unreal" / "JuiceJointCity.uproject"
SOURCE = ROOT / "Unreal" / "Source" / "JuiceJointCity"
CONFIG = ROOT / "Unreal" / "Config"

errors = []
warnings = []

def require(condition, message):
    if not condition:
        errors.append(message)

def read(path):
    return path.read_text(encoding="utf-8")

try:
    project = json.loads(read(PROJECT))
except Exception as exc:
    print(f"FAIL: invalid .uproject JSON: {exc}")
    sys.exit(1)

module_names = {m.get("Name") for m in project.get("Modules", [])}
require("JuiceJointCity" in module_names, "uproject is missing the JuiceJointCity runtime module")
plugins = {p.get("Name"): p.get("Enabled") for p in project.get("Plugins", [])}
require(plugins.get("EnhancedInput") is True, "EnhancedInput plugin is not enabled")
require(plugins.get("PixelStreaming") is True, "PixelStreaming plugin is not enabled")

build_cs = SOURCE / "JuiceJointCity.Build.cs"
require(build_cs.exists(), "missing module Build.cs")
if build_cs.exists():
    build_text = read(build_cs)
    require('public class JuiceJointCity : ModuleRules' in build_text, "Build.cs module class does not match module name")
    for dep in ("Core", "CoreUObject", "Engine", "InputCore", "UMG", "Slate", "SlateCore"):
        require(f'"{dep}"' in build_text, f"Build.cs missing dependency {dep}")

for target_name, expected_type in (("JuiceJointCity.Target.cs", "Game"), ("JuiceJointCityEditor.Target.cs", "Editor")):
    target = ROOT / "Unreal" / "Source" / target_name
    require(target.exists(), f"missing target file {target_name}")
    if target.exists():
        data = read(target)
        require(f"TargetType.{expected_type}" in data, f"{target_name} is not a {expected_type} target")
        require('ExtraModuleNames.Add("JuiceJointCity")' in data, f"{target_name} does not include JuiceJointCity module")

header_files = list((SOURCE / "Public").glob("*.h")) + list((SOURCE / "Private").glob("*.h"))
source_files = list((SOURCE / "Private").glob("*.cpp"))
require(bool(header_files), "no Unreal public/private headers found")
require(bool(source_files), "no Unreal private .cpp files found")

for path in header_files:
    data = read(path)
    generated = re.findall(r'^#include\s+"([^"]+\.generated\.h)"\s*$', data, re.M)
    if generated:
        last_include = [m.group(1) for m in re.finditer(r'^#include\s+"([^"]+)"\s*$', data, re.M)]
        require(last_include and last_include[-1].endswith(".generated.h"),
                f"{path.relative_to(ROOT)}: generated header must be the final include")

local_names = {p.name for p in header_files + source_files}
for path in header_files + source_files:
    data = read(path)
    for include in re.findall(r'^#include\s+"([^"]+)"', data, re.M):
        if include.endswith(".generated.h"):
            continue
        if Path(include).name in local_names:
            candidates = [path.parent / include, SOURCE / "Public" / include, SOURCE / "Private" / include]
            require(any(candidate.exists() for candidate in candidates),
                    f'{path.relative_to(ROOT)}: unresolved project include "{include}"')
        elif include.startswith(("JJ", "JuiceJoint")):
            errors.append(f'{path.relative_to(ROOT)}: unresolved project include "{include}"')

engine_ini = CONFIG / "DefaultEngine.ini"
input_ini = CONFIG / "DefaultInput.ini"
require(engine_ini.exists(), "missing Config/DefaultEngine.ini")
require(input_ini.exists(), "missing Config/DefaultInput.ini")
if engine_ini.exists():
    engine_text = read(engine_ini)
    require("/Script/JuiceJointCity.JJCityGameMode" in engine_text,
            "DefaultEngine.ini does not point to JJCityGameMode")
if input_ini.exists():
    input_text = read(input_ini)
    for axis in ("MoveForward", "MoveRight", "Turn", "LookUp"):
        require(f'AxisName="{axis}"' in input_text, f"missing legacy axis mapping: {axis}")
    for mapping in (
        'ActionName="Pause",Key=Escape',
        'ActionName="Pause",Key=Gamepad_Special_Right',
        'ActionName="Sprint",Key=Gamepad_LeftThumbstick',
    ):
        require(mapping in input_text, f"missing expected action mapping: {mapping}")
    require("bAlwaysShowTouchInterface=True" in input_text,
            "touch interface is not configured to always show")
    require("DefaultVirtualJoysticks" in input_text,
            "default virtual joystick interface is not configured")

character_cpp = SOURCE / "Private" / "JJCityCharacter.cpp"
if character_cpp.exists():
    data = read(character_cpp)
    for binding in ('BindAxis(TEXT("MoveForward")', 'BindAxis(TEXT("MoveRight")',
                    'BindAxis(TEXT("Turn")', 'BindAxis(TEXT("LookUp")',
                    'BindAction(TEXT("Jump")', 'BindAction(TEXT("Sprint")',
                    'BindAction(TEXT("Interact")'):
        require(binding in data, f"character input binding missing: {binding}")

game_mode_cpp = SOURCE / "Private" / "JJCityGameMode.cpp"
if game_mode_cpp.exists():
    data = read(game_mode_cpp)
    require('#include "JJCityPlayerController.h"' in data,
            "GameMode does not include JJCityPlayerController")
    require("PlayerControllerClass = AJJCityPlayerController::StaticClass()" in data,
            "GameMode does not assign the custom player controller")

controller_cpp = SOURCE / "Private" / "JJCityPlayerController.cpp"
widget_cpp = SOURCE / "Private" / "JJSettingsWidget.cpp"
for path in (controller_cpp, widget_cpp):
    require(path.exists(), f"missing settings UI source: {path.relative_to(ROOT)}")
if controller_cpp.exists():
    data = read(controller_cpp)
    require('BindAction(TEXT("Pause")' in data, "player controller does not bind Pause")
    require("CreateWidget<UJJSettingsWidget>" in data, "player controller does not create the settings widget")
    require("SetInputMode(GameOnly)" in data, "player controller does not restore game-only input mode")
    require("FocusDefaultControl" in data, "player controller does not focus a settings control")
    require("SetIgnoreMoveInput(bOpen)" in data and "SetIgnoreLookInput(bOpen)" in data,
            "settings overlay does not suppress accidental movement/look")
    require("!bOpen && ActiveInputDevice == EJJActiveInputDevice::Touch" in data,
            "touch action buttons are not hidden while settings are open")
    require("TouchSprintReleased();" in data and "TouchJumpReleased();" in data,
            "opening settings does not release held movement actions")
    require("ActiveInputDevice == EJJActiveInputDevice::Touch" in data and "TouchSprintReleased();" in data and "TouchJumpReleased();" in data,
            "controller does not safely release held sprint on touch-mode transitions")
    require("LoadLocalSettings" in data and "SaveLocalSettings" in data,
            "player controller is missing local settings persistence")
    require("UGameplayStatics::SaveGameToSlot" in data,
            "player controller does not write local preferences")
    require("InputKey(const FInputKeyParams& Params)" in data and "Params.IsGamepad()" in data,
            "player controller does not detect gamepad input")
    require("InputTouch(" in data and "EJJActiveInputDevice::Touch" in data,
            "player controller does not detect touch input")
    require("IsTouchInputActive" in data and "GetInputTouchState" in data,
            "player controller does not disambiguate virtual touch joysticks from gamepads")
    require("InputAxis(FKey Key" in data and "Key.IsVirtual()" in data,
            "player controller does not detect active input from axes")
    for touch_action in ("TouchJumpPressed", "TouchJumpReleased", "TouchSprintPressed", "TouchSprintReleased", "TouchInteract"):
        require(touch_action in data, f"player controller is missing touch action route: {touch_action}")
if widget_cpp.exists():
    data = read(widget_cpp)
    for feature in ("BuildInterface", "HandleMenuButtonClicked", "HandleResumeClicked",
                    "HandleSensitivityChanged", "HandleInvertLookChanged", "SetMenuOpen",
                    "SetActiveInputLabel", "ActiveInputLabel", "FocusDefaultControl",
                    "SetTouchControlsVisible", "SetTouchMenuButtonVisible", "HandleJumpPressed",
                    "HandleJumpReleased", "TouchJumpButton->OnPressed.AddDynamic",
                    "TouchJumpButton->OnReleased.AddDynamic", "TouchJumpButton->SetVisibility", "HandleSprintPressed",
                    "HandleSprintReleased", "HandleInteractClicked",
                    "TouchSprintButton->OnPressed.AddDynamic",
                    "TouchSprintButton->OnReleased.AddDynamic",
                    "TouchInteractButton->OnClicked.AddDynamic",
                    "SensitivitySlider->SetIsFocusable", "InvertLookCheckBox->SetIsFocusable"):
        require(feature in data, f"settings widget is missing {feature}")

settings_save = SOURCE / "Public" / "JJCitySettingsSaveGame.h"
require(settings_save.exists(), "missing local settings SaveGame class")
if settings_save.exists():
    save_text = read(settings_save)
    require(re.search(r"UPROPERTY\([^)]*SaveGame[^)]*\)\s+float LookSensitivity", save_text) is not None,
            "SaveGame class does not serialize LookSensitivity")
    require(re.search(r"UPROPERTY\([^)]*SaveGame[^)]*\)\s+bool bInvertLookY", save_text) is not None,
            "SaveGame class does not serialize bInvertLookY")


communication_types = SOURCE / "Public" / "JJCommunicationTypes.h"
require(communication_types.exists(), "missing communication channel data types")
if communication_types.exists():
    comm_text = read(communication_types)
    for symbol in ("EJJCommunicationChannel", "EJJVoiceTransmitMode",
                   "EJJCommunicationConnectionState", "FJJCommunicationParticipant"):
        require(symbol in comm_text, f"communication data model is missing {symbol}")
    for channel in ("Proximity", "Party", "Team", "Direct", "LocalText", "PartyText", "TeamText"):
        require(re.search(r"\b" + channel + r"\b", comm_text) is not None,
                f"communication channel scope is missing {channel}")

if settings_save.exists():
    for field in ("bVoiceChatEnabled", "bMicrophoneMuted", "bDeafenAllVoice",
                  "VoiceTransmitMode", "VoiceInputVolume", "VoiceOutputVolume",
                  "VoiceProximityRange", "bTextChatEnabled"):
        require(re.search(r"UPROPERTY\([^)]*SaveGame[^)]*\)\s+(?:bool|float|EJJVoiceTransmitMode)\s+" + field,
                          save_text) is not None,
                f"SaveGame class does not serialize communication preference {field}")
    require("bVoiceChatEnabled = false" in save_text and "bMicrophoneMuted = true" in save_text,
            "voice preferences must default to opt-in and microphone-muted")

activity_cpp = SOURCE / "Private" / "JJActivityComponent.cpp"
if activity_cpp.exists() and "ServerFinishActivity_Implementation(int32 Score)" in read(activity_cpp):
    warnings.append("Activity score is client-submitted; server currently checks range and minimum duration, not gameplay proof.")

maps_dir = ROOT / "Unreal" / "Content" / "Maps"
if not maps_dir.exists() or not any(maps_dir.rglob("*.umap")):
    warnings.append("No authored .umap level found; the project has no committed playable city map yet.")

if errors:
    print("STATIC CHECKS: FAIL")
    for item in errors:
        print(f" - {item}")
else:
    print("STATIC CHECKS: PASS")
    print(" - Project JSON, module dependencies and target files valid")
    print(f" - Checked {len(header_files)} headers and {len(source_files)} C++ source files")
    print(" - Project includes, game mode, settings widget and input mappings checked")

for item in warnings:
    print(f"WARNING: {item}")

sys.exit(1 if errors else 0)
