import json
from pathlib import Path


ROOT = Path(__file__).parents[1]


def test_feature_manifest_is_well_formed_and_safe():
    data = json.loads((ROOT / "config" / "features.json").read_text(encoding="utf-8"))

    assert data["schemaVersion"] == 1
    assert data["project"] == "Wii DNSploit"
    assert data["storage"]["default"] == "SD"
    assert data["storage"]["autoExecuteDownloads"] is False
    assert data["safety"]["requireUserConfirmationBeforeLaunch"] is True

    features = data["features"]
    ids = [feature["id"] for feature in features]
    assert len(ids) == len(set(ids))
    assert all(feature["status"] in {"planned", "research", "prototype", "verified"} for feature in features)

    by_id = {feature["id"]: feature for feature in features}
    assert by_id["devkit-menu"]["shortcut"] == "A+1+2+DOWN+B"
    assert by_id["kai-mod-menu"]["shortcut"] == "A+1+2+UP+B"
    assert by_id["kai-mod-menu"]["owner"] == "KaiDevious"
    assert by_id["native-2k-4k"]["status"] == "research"
    assert "original Wii" in by_id["native-2k-4k"]["constraint"]


def test_fat32_formatter_scope_and_write_gate():
    data = json.loads((ROOT / "config" / "features.json").read_text(encoding="utf-8"))
    formatter = next(feature for feature in data["features"] if feature["id"] == "fat32-formatter")

    assert formatter["status"] == "prototype"
    assert formatter["targets"] == ["SD", "USB"]
    assert formatter["implementedTargets"] == ["SD"]
    assert formatter["disabledTargets"] == ["USB"]
    assert formatter["destructive"] is True
    assert "Wii NAND" in formatter["forbiddenTargets"]
    assert "Exactly one ordinary MBR primary partition" in formatter["supportedLayout"]
    assert "not verified physical-device capacity" in formatter["capacitySemantics"]
    assert "compile-time locked" in formatter["writeGate"]
    requirements = set(formatter["requirements"])
    assert "explicit SD target selection" in requirements
    assert "existing partition size and layout preview" in requirements
    assert "final LBA read check and exact MBR revalidation" in requirements
    assert "safe unmount and post-format remount verification" in requirements
    assert "USB formatting disabled until safe device identity selection exists" in requirements

    header = (ROOT / "homebrew" / "source" / "fat32_format.h").read_text(encoding="utf-8")
    source = (ROOT / "homebrew" / "source" / "fat32_format.c").read_text(encoding="utf-8")
    assert "#define DNSA_FORMATTER_WRITE_ENABLED 0" in header
    assert "GPT protective MBR detected" in source
    assert "is_supported_source_type" in source
    assert "build_plan(mbr, true" in source
    assert "fatMountSimple(\"sd\", &__io_wiisd)" in source
    inspect_body = source.split("bool fat32_inspect_sd(", 1)[1].split("static bool write_sectors(", 1)[0]
    format_body = source.split("bool fat32_format_sd(", 1)[1]
    assert "DNSA_FORMATTER_WRITE_ENABLED" not in inspect_body
    assert "#if !DNSA_FORMATTER_WRITE_ENABLED" in format_body
    main_source = (ROOT / "homebrew" / "source" / "main.c").read_text(encoding="utf-8")
    assert 'sd_ready = fatMountSimple("sd", &__io_wiisd);' in main_source
