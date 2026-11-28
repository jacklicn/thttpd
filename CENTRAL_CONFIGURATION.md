# Single runtime configuration file

Edit **`thttpd.conf`** and start the daemon with `./thttpd -C /absolute/path/thttpd.conf -D` (remove `-D` to daemonise). No rebuild is required for the supported settings. Command-line arguments processed **after** `-C` override those values.

The same file can configure the optional TLS frontend: `./thttpd-tls -f /absolute/path/thttpd.conf`. The TLS frontend is built only when the optional OpenSSL build is enabled; it still runs as a separate process. TLS keys `tls_cert`, `tls_key`, `tls_port`, `tls_backend_port`, `tls_listen`, `tls_user` are supported. TLS command-line values are processed first and the config file overrides them.

Runtime keys cover the legacy thttpd options, `php_enabled`, `php_fpm_socket`, `php_max_request_seconds`, `php_max_request_body_bytes`, DDoS toggles and limits, CGI hardening toggle and resource limits, and TLS frontend settings. Numeric values are nonnegative decimal integers; invalid runtime values are rejected. Changes take effect on process restart, **not** live reload.

**Still fixed at build time:** support for OpenSSL itself, the size of the DDoS IP tracking table (1024), the compiled FastCGI handler and existing upstream compile-time feature switches. `php_max_concurrent_requests` was a previously advertised but unenforced setting and has not been represented as an operational runtime limit. The PHP source disclosure guard remains active when PHP is disabled. The FastCGI integration has not been validated with a real PHP-FPM/WordPress stack.

Ensure the PHP-FPM socket is accessible to the daemon user and keep certificates/private keys outside the document root.
