from pathlib import Path
import runpy
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class SelfTestRegression(unittest.TestCase):
    def test_stage_copies_selftest_component(self):
        stage_sources = runpy.run_path(str(ROOT / "tools/check-firmware.py"))["stage_sources"]
        with tempfile.TemporaryDirectory() as directory:
            stage = Path(directory)
            stage_sources(ROOT, stage)
            relative = Path("components/shs_selftest/request_parser.h")
            self.assertEqual((stage / relative).read_bytes(), (ROOT / relative).read_bytes())

    def test_v4_cloud_registration_does_not_log_credentials(self):
        source = (ROOT / "waterp1meterkit-v4/cloud.yaml").read_text()
        for line in source.splitlines():
            if "ESP_LOG" in line:
                for value in ("body.c_str()", "cloud_device_token)", "cloud_device_id)"):
                    self.assertNotIn(value, line)
        self.assertIn('root["token"]', source)
