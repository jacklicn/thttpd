# Experimental PHP-FPM integration

This source includes an **experimental** FastCGI bridge; it has **not** been validated with a running PHP-FPM instance or WordPress. Do not deploy to production.

- Set `PHP_ENABLED` to `1` in `php_config.h` and set `PHP_FPM_SOCKET` to a Unix socket accessible to thttpd's unprivileged account.
- Build with `./configure && make`. `PHP_ENABLED=0` remains the default and denies PHP source delivery.
- The bridge executes `.php` via PHP-FPM, never by serving source. Other PHP-like extensions are blocked.
- `index.php` is considered as a directory index only when PHP is enabled.
- With chroot enabled, the PHP-FPM Unix socket and `SCRIPT_FILENAME` paths must be accessible and mapped correctly to PHP-FPM's filesystem. The current implementation does not translate host paths automatically.
- WordPress pretty-permalink rewrite fallback, full-duplex FastCGI streaming, real PHP-FPM integration testing, and production security review are outstanding.
- CGI subprocess limits and timeouts from existing configuration remain in effect where applicable.

## Validation evidence
Both compile-time variants built successfully with GCC on Linux. A minimal mock FastCGI responder returned a test response through the bridge. Real PHP-FPM, POST uploads, WordPress, and TLS integration remain untested.
