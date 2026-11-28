# FastCGI GET request fix

The legacy parser uses `(size_t)-1` for an absent `Content-Length`. Earlier FastCGI code treated this as a positive body length, rejecting all normal GET requests before connecting to the FastCGI socket.

The bridge now sets the body length only for POST requests with a present Content-Length. A local Unix-socket mock FastCGI server returned a successful HTTP 200 response from a running thttpd process after the fix.

PHP-FPM and WordPress are **not** installed or tested in this environment. The FastCGI bridge is still experimental. The configured socket path in `php_config.h` is a local test path and must be changed for deployment. Do not deploy this build as a production WordPress server without further validation.
