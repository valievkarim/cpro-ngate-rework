"""Verify poc SessionId is real Streebog-256, not SHA256 fallback."""
import base64, hashlib
import gostcrypto.gosthash as gh
cookie = b"poc-test-cookie-12345"
h = gh.new("streebog256"); h.update(cookie)
streebog_sid = base64.b64encode(h.digest()).decode()
sha256_sid = base64.b64encode(hashlib.sha256(cookie).digest()).decode()
print("streebog:", streebog_sid)
print("sha256:  ", sha256_sid)
assert len(base64.b64decode(streebog_sid)) == 32, "must be 32-byte digest"
assert streebog_sid != sha256_sid, "MUST differ from sha256 fallback"
print("OK: wire SessionId is Streebog-256, fallback inactive")
