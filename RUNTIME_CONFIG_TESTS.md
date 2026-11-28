# Runtime configuration verification (2026-11-28)

- `make -j2`: PASS (thttpd daemon).
- `gcc -O2 -o /tmp/thttpd-tls-config-test tls_frontend.c -lssl -lcrypto`: PASS (optional TLS frontend source).
- `./thttpd -V`: PASS (`thttpd/2.26-L2K`).
- Invalid `php_enabled=banana`: PASS (startup rejected with exit 1).
- Runtime config `port=18931`, `dir=/tmp/thttpd-config-test`, `user=root`, `php_enabled=0`, `ddos_enabled=0`: PASS (GET index.html returned HTTP 200).
- PHP source protection with `php_enabled=0`: PASS (`secret.php` returned HTTP 403, source not exposed).
- Shared daemon config containing `tls_cert=...`: PASS (HTTP 200; daemon ignores frontend-only key).
- Actual PHP-FPM, WordPress, and TLS handshake: NOT TESTED.

Configuration changes require a process restart. Fixed-size tables, optional OpenSSL build flags, and upstream compile-time features are not runtime configurable. `php_max_concurrent_requests` is not enforced and was not migrated as a working option.
