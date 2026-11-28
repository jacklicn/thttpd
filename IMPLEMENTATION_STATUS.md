# Implementation status — thttpd 2.26-L2K

This document describes the implementation state in this source snapshot. A checked item means the relevant code was inspected; it does **not** imply comprehensive security or runtime testing.

## Optional OpenSSL HTTPS frontend (new)

- [x] `./configure --with-openssl` conditionally builds the separate `thttpd-tls` executable linked to OpenSSL; the default and `--without-openssl` builds remain OpenSSL-free.
- [x] The TLS frontend supports TLS 1.2+ and PEM certificate/key loading, with bounded nonblocking relay buffers and a 30-second I/O timeout.
- [x] Local Linux smoke tests: HTTP and HTTPS static GET returned HTTP 200; TLS 1.2 and TLS 1.3 handshakes succeeded; IPv6 frontend listener accepted connections.
- [x] The HTTPS frontend drops privileges when started as root; the backend retains its existing `-u` support.
- [ ] Native in-process TLS integration in `thttpd`: **not implemented**. HTTPS is provided by a separate executable, not the legacy event loop.
- [ ] HTTPS-specific CGI environment and redirect correctness: **not implemented**. CGI/SSI are forwarded as HTTP bytes but cannot reliably detect HTTPS. See `TLS_README.md`.
- [ ] Extended TLS security review, load/fuzz testing, portability, and complete IPv6 HTTPS request verification.

## Verified in the bundled source

- [x] **Privilege-drop hardening:** when started as root, `initgroups(user, gid)` is called before `chroot()` and a failure is fatal. `setgid()` and `setuid()` failures are fatal, and the resulting effective UID/GID are checked. The existing `-u` user-selection mechanism remains in place.
- [x] **Directory listings:** the listing loop in `libhttpd.c` skips dot-prefixed entries as documented in `TODO`.
- [x] **Nonblocking file open:** `mmc.c` opens files with `O_RDONLY | O_NONBLOCK`.
- [x] **TCP_NODELAY:** `thttpd.c` applies `TCP_NODELAY` after `httpd_start_request()`.
- [x] **Basic authentication cache metadata:** the single-entry cache compares password-file change time, size, inode, device, and modification time. This is a partial hardening measure, not a complete cache/race redesign.

## Not verified as complete / outstanding

- [ ] IPv6: dual-stack end-to-end testing and edge cases.
- [ ] Virtual hosts: host mapping, numeric-address/no-Host cases, and symlink boundary validation.
- [ ] CGI and PATH_INFO: authorization and execution review, including the ACME News issue.
- [ ] Authentication: end-to-end tests and full cache/race redesign.
- [ ] Permissions: parent-directory traversal, symlink behaviour, and race-condition review.
- [ ] HTTP keep-alive: persistent connection handling and request framing.
- [ ] Stat cache: implementation with safe invalidation.
- [ ] Tasklets: event-driven architecture rewrite.
- [ ] Remaining unchecked entries in `TODO`: no completion claim is made for these.

## Verification limitations

This snapshot includes Linux builds with and without OpenSSL and a basic loopback HTTP/HTTPS smoke test. It does **not** include comprehensive privileged runtime tests, sanitizer runs, fuzzing, TLS load tests, or platform portability testing. Previous build claims should not be interpreted as verification of all outstanding features.

Do not treat this snapshot as independently validated for public-facing production deployment.

## Compile-time abuse mitigation (2026-11-28)

- [x] Added `ddos_config.h` to allow operators to set limits before compiling.
- [x] HTTP admission: bounded per-IP table, connection cap, rolling 60-second fixed-window counter, temporary cooldown, and global connection cap.
- [x] HTTP: configurable header-read inactivity timeout and request-header buffer ceiling.
- [x] Optional OpenSSL frontend: per-IP admission, bounded child-process count, temporary cooldown, and TLS handshake deadline.
- [x] Compiles on Linux with `./configure --with-openssl` and `./configure --without-openssl`.
- [ ] No HTTP 429 response yet: rejected connections are closed.
- [ ] No comprehensive adversarial/load testing; not a substitute for upstream DDoS protection.

The rate setting is per accepted TCP connection (one HTTP request per connection in the legacy server), not a sophisticated per-URL/application-layer limiter. TLS frontend limits apply independently of the backend limits. Defaults are editable and enabled in `ddos_config.h`; setting `DDOS_ENABLED` to `0` removes the added checks at compile time. These features are not claimed to stop large-scale DDoS attacks.

## Local resource and privilege hardening (this update)

- [x] `local_security_config.h` controls CGI-only `setrlimit` enforcement at compile time (CPU, virtual address space, file size and open descriptors). Failed limits prevent CGI execution.
- [x] On Linux, CGI child uses `PR_SET_NO_NEW_PRIVS` before exec when available; failure prevents execution.
- [x] `thttpd-hardened.service.example` provides optional service-level restrictions and cgroup resource ceilings.
- [ ] CGI integration and systemd sandbox runtime tests have not been completed.
- [ ] No claim of preventing kernel privilege-escalation exploits, malicious local users outside the service, or aggregate CGI process-tree exhaustion.

## PHP-FPM (2026-11-28)
- **Implemented:** fail-closed static PHP source disclosure guard in `libhttpd.c`, configurable constants in `php_config.h`.
- **Not implemented:** FastCGI client, PHP execution, POST forwarding, socket timeouts, concurrency handling, end-to-end tests. PHP requests return HTTP 403. Do not enable PHP for production on this basis.

## PHP source guard review (2026-11-28)
- [x] Static PHP source guard recognises mixed-case `.php`, `.phtml`, `.phar`, and legacy numbered `.phpN` suffixes, including PATH_INFO.
- [x] HTTP-only build tested after change; standalone guard tests cover mixed-case and negative paths.
- [ ] PHP-FPM FastCGI protocol client and WordPress runtime: **not implemented or tested**.
- [ ] Test against real PHP-FPM, MariaDB and WordPress before deployment.

## Experimental FastCGI bridge (2026-11-28)
- **Implemented (experimental):** compile-time PHP_ENABLED switch (default 0), Unix-socket FastCGI/1.0 client, CGI environment forwarding, bounded POST body forwarding, FastCGI response streaming, per-operation socket timeouts, conditional index.php directory index, fail-closed PHP source guard.
- **NOT verified:** runtime with actual PHP-FPM, WordPress installation, permalinks, uploads, concurrent requests, TLS front-end interoperability, chroot socket/path mapping, comprehensive security audit.
- **Known constraints:** FastCGI client runs in forked CGI process, uploads are forwarded before response consumption (large bidirectional streams can stall), no end-to-end deadline, no WordPress rewrite fallback, and PHP-FPM filesystem paths must match thttpd's view. This build is not production-ready.
- **Build setting:** edit php_config.h to PHP_ENABLED 1; default remains 0.
- **Validation performed:** HTTP-only and PHP-enabled source builds both passed; a mock Unix-socket FastCGI responder test passed basic BEGIN_REQUEST, PARAMS, empty STDIN and STDOUT/END_REQUEST framing. This does not validate real PHP execution or WordPress.

## FastCGI path fix (2026-11-28)
- [x] Preserve relative script subdirectories when constructing `SCRIPT_FILENAME`; previously basename truncation broke nested PHP files.
- [ ] PHP-FPM end-to-end execution, WordPress install/login/permalinks/uploads and HTTPS integration remain unverified.
- [ ] Diagnose the previously observed empty HTTP response under PHP requests.
- [ ] Add a true overall FastCGI deadline and bounded bidirectional POST/response handling.

### 2026-11-28 FastCGI GET regression
- **Fixed and mock-tested:** GET requests no longer treat the absent Content-Length sentinel (`(size_t)-1`) as an oversized POST body. Verified a real thttpd HTTP 200 response with a Unix-socket mock FastCGI responder.
- **Not yet verified:** real PHP-FPM, WordPress, POST uploads, HTTPS/PHP and full security review.

## 2026-11-28 runtime configuration migration
`thttpd.conf` now supports daemon, PHP-FPM, DDoS, and CGI hardening runtime settings; `thttpd-tls -f thttpd.conf` supports TLS frontend settings when compiled. See CENTRAL_CONFIGURATION.md and RUNTIME_CONFIG_TESTS.md. Not all upstream compile-time feature switches can be migrated without architectural changes. Real PHP-FPM and WordPress tests remain outstanding.
