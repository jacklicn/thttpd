/* PHP execution policy. FastCGI bridge is experimental and requires PHP-FPM runtime testing.
 * Enable only after verifying PHP-FPM socket permissions and chroot paths.
 * The source-disclosure guard is ALWAYS active.
 */
#ifndef THTTPD_PHP_CONFIG_H
#define THTTPD_PHP_CONFIG_H
#include <stddef.h>
#define PHP_ENABLED 1
#define PHP_FPM_SOCKET "/tmp/thttpd-fpm-test.sock"
#define PHP_MAX_REQUEST_SECONDS 30
#define PHP_MAX_REQUEST_BODY_BYTES (16UL * 1024UL * 1024UL)
#define PHP_MAX_CONCURRENT_REQUESTS 20

/* Case-insensitive suffix comparison without locale-dependent behaviour.
 * PHP variants may be mapped by the host PHP handler; deny their static
 * delivery as a precaution. A slash after the suffix denotes PATH_INFO.
 */
static int php_ascii_equal(char a, char b) {
    if (a >= 'A' && a <= 'Z') a = (char)(a + ('a' - 'A'));
    if (b >= 'A' && b <= 'Z') b = (char)(b + ('a' - 'A'));
    return a == b;
}
static int php_match_suffix(const char *p, const char *ext) {
    size_t i;
    for (i = 0; ext[i]; ++i) {
        if (!p[i] || !php_ascii_equal(p[i], ext[i])) return 0;
    }
    return p[i] == '\0' || p[i] == '/';
}
static int php_is_script_path(const char *path) {
    const char *p;
    if (!path) return 0;
    for (p = path; *p; ++p) {
        if (*p == '.' && (php_match_suffix(p, ".php") ||
                          php_match_suffix(p, ".phtml") ||
                          php_match_suffix(p, ".phar") ||
                          php_match_suffix(p, ".php3") ||
                          php_match_suffix(p, ".php4") ||
                          php_match_suffix(p, ".php5") ||
                          php_match_suffix(p, ".php7") ||
                          php_match_suffix(p, ".php8"))) return 1;
    }
    return 0;
}
#endif
