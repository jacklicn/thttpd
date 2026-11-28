# PHP integration test results — 2026-11-28

- HTTP-only configure/build: PASS.
- OpenSSL-enabled configure/build: PASS.
- Standalone PHP extension source-disclosure guard tests: 11 PASS.
- FastCGI client: NOT IMPLEMENTED.
- PHP-FPM / WordPress / database runtime: NOT TESTED (services unavailable).

This archive **does not execute PHP** and is not WordPress-ready. PHP requests remain denied to avoid source disclosure.

## 2026-11-28: FastCGI GET regression fix

**Fixed:** The CGI subprocess used `hc->contentlength > 0` for GET requests. In this codebase, an absent Content-Length is represented by `(size_t)-1`, so GET requests were incorrectly rejected as oversized before attempting the FastCGI socket connection. The bridge now forwards a body only for POST requests with a specified Content-Length.

**Verified:** Built the modified source and ran a real thttpd process against a local Unix-domain mock FastCGI server. A GET of `/test.php` returned `HTTP/1.0 200 OK` and `HELLO-PHP`. The mock recorded FCGI_BEGIN_REQUEST, FCGI_PARAMS, and empty FCGI_STDIN. This verifies the basic GET request/response bridge, **not PHP-FPM or WordPress**.

**Outstanding:** Test actual PHP-FPM, POST bodies/uploads, cookies, PHP errors, path info, WordPress rewrites, TLS and timeouts. PHP_ENABLED remains experimental.
