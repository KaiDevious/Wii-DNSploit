import json
from pathlib import Path


def test_feature_manifest_is_well_formed_and_safe():
    manifest_path = Path(__file__).parents[1] / "config" / "features.json"
    data = json.loads(manifest_path.read_text(encoding="utf-8"))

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


def test_fat32_formatter_is_scoped_and_destructive_by_design():
    manifest_path = Path(__file__).parents[1] / "config" / "features.json"
    data = json.loads(manifest_path.read_text(encoding="utf-8"))
    formatter = next(feature for feature in data["features"] if feature["id"] == "fat32-formatter")

    assert formatter["status"] == "research"
    assert formatter["targets"] == ["SD", "USB"]
    assert formatter["destructive"] is True
    assert "Wii NAND" in formatter["forbiddenTargets"]
    requirements = set(formatter["requirements"])
    assert "explicit target selection" in requirements
    assert "capacity and partition layout display" in requirements
    assert "second confirmation before formatting" in requirements
    assert "safe unmount and post-format verification" in requirements
    assert "refuse ambiguous or unsupported layouts" in requirements
