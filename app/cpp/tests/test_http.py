"""Integration test of the actual C++ executable, with isolated user data."""
import contextlib
import json
import pathlib
import subprocess
import sys
import tempfile
import urllib.request
import urllib.error

ROOT = pathlib.Path(__file__).resolve().parents[3]
BINARY = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "build/geneapp"
PORT = 18765
ORIGIN = f"http://127.0.0.1:{PORT}"


def call(path, payload=None, *, origin=ORIGIN, status=200):
    body = None if payload is None else json.dumps(payload).encode("utf-8")
    headers = {"X-GeneApp": "1", "Origin": origin, "Content-Type": "application/json"}
    request = urllib.request.Request(ORIGIN + path, data=body, headers=headers)
    try:
        response = urllib.request.urlopen(request, timeout=5)
    except urllib.error.HTTPError as error:
        response = error
    with response:
        assert response.status == status, (path, response.status, response.read())
        return json.load(response)


@contextlib.contextmanager
def server(data):
    process = subprocess.Popen(
        [str(BINARY.resolve()), "--port", str(PORT), "--web", str(ROOT / "app/web"), "--data", str(data)],
        stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
    )
    try:
        assert process.stdout.readline().startswith("READY"), process.stderr.read()
        yield
    finally:
        process.terminate()
        process.wait(timeout=5)


def main():
    with tempfile.TemporaryDirectory() as directory:
        data = pathlib.Path(directory) / "data.json"
        prefs = {"theme": "dark", "lang": "en", "motion": "off"}
        with server(data):
            assert call("/api/health")["ok"]
            with urllib.request.urlopen(ORIGIN + "/", timeout=5) as page:
                assert b"GeneApp" in page.read()
            assert call("/api/storage") == {}
            call("/api/storage", {"key": "geneapp-prefs", "value": prefs})
            call("/api/storage", {"key": "geneapp-prefs", "value": prefs}, origin="https://invalid.example", status=403)
            result = call("/api/analyze", {"id": "test", "mode": "detailed", "parts": [
                {"type": "gene", "name": "Example", "sequence": "ATGC"}
            ]})
            assert result["state"] == "completed" and result["result"]["symbols"] == 4
            assert result["result"]["A"] == 1 and not result["issues"]
            result = call("/api/analyze", {"id": "test", "mode": "detailed", "parts": [
                {"type": "gene", "name": "Example", "sequence": "AX"}
            ]})
            assert result["issues"][0]["base"] == 1 and not result["result"]
            assert result["history"][0]["current"] is False
        with server(data):
            assert call("/api/storage")["geneapp-prefs"] == prefs
    print("GeneApp: HTTP API, validation, origin protection and restart passed")


if __name__ == "__main__":
    main()
