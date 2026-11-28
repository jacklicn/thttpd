/* Optional PHP-FPM FastCGI/1.0 client, used only in the CGI subprocess.
 * No PHP source is served statically if this handler fails.
 */
#ifndef THTTPD_PHP_FASTCGI_H
#define THTTPD_PHP_FASTCGI_H
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/time.h>
#include <limits.h>

static int fcgi_write_all(int fd, const void *buf, size_t n) {
    const unsigned char *p = (const unsigned char *)buf;
    while (n) {
        ssize_t r = write(fd, p, n);
        if (r < 0 && errno == EINTR) continue;
        if (r <= 0) return -1;
        p += r; n -= (size_t)r;
    }
    return 0;
}
static int fcgi_read_all(int fd, void *buf, size_t n) {
    unsigned char *p = (unsigned char *)buf;
    while (n) {
        ssize_t r = read(fd, p, n);
        if (r < 0 && errno == EINTR) continue;
        if (r <= 0) return -1;
        p += r; n -= (size_t)r;
    }
    return 0;
}
static int fcgi_record(int fd, unsigned char type, const void *data, size_t len) {
    unsigned char h[8] = {1, type, 0, 1, 0, 0, 0, 0};
    if (len > 65535) return -1;
    h[4] = (unsigned char)(len >> 8);
    h[5] = (unsigned char)len;
    if (fcgi_write_all(fd, h, sizeof(h)) < 0) return -1;
    return len ? fcgi_write_all(fd, data, len) : 0;
}
static size_t fcgi_length(unsigned char *p, size_t n) {
    if (n < 128) { p[0] = (unsigned char)n; return 1; }
    p[0] = (unsigned char)((n >> 24) | 0x80);
    p[1] = (unsigned char)(n >> 16);
    p[2] = (unsigned char)(n >> 8);
    p[3] = (unsigned char)n;
    return 4;
}
static int fcgi_param(int fd, const char *name, const char *value) {
    unsigned char p[65535], *q = p;
    size_t nl = strlen(name), vl = strlen(value);
    if (nl + vl + 8 > sizeof(p)) return -1;
    q += fcgi_length(q, nl);
    q += fcgi_length(q, vl);
    memcpy(q, name, nl); q += nl;
    memcpy(q, value, vl); q += vl;
    return fcgi_record(fd, 4, p, (size_t)(q - p));
}
static int php_fpm_bridge(char *const *envp, const char *script, size_t body_len) {
    int fd = -1, output_started = 0, result = -1;
    struct sockaddr_un addr;
    struct timeval tv;
    unsigned char buf[8192], header[8];
    char path[PATH_MAX], *cwd;
    char *const *e;
    size_t remain;
    static const unsigned char begin[8] = {0, 1, 0, 0, 0, 0, 0, 0};
    if (body_len > PHP_MAX_REQUEST_BODY_BYTES) goto done;
    if (!script || script[0] == '/') goto done;
    /* Preserve relative subdirectories: WordPress uses wp-admin/ and wp-includes/. */
    if (strstr(script, "../") || !strcmp(script, "..") || strstr(script, "/..")) goto done;
    cwd = getcwd(path, sizeof(path));
    if (!cwd || strlen(path) + strlen(script) + 2 >= sizeof(path)) goto done;
    strcat(path, "/"); strcat(path, script);
    fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd < 0) goto done;
    tv.tv_sec = PHP_MAX_REQUEST_SECONDS;
    tv.tv_usec = 0;
    if (setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0 ||
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv)) < 0) goto done;
    memset(&addr, 0, sizeof(addr)); addr.sun_family = AF_UNIX;
    if (strlen(PHP_FPM_SOCKET) >= sizeof(addr.sun_path)) goto done;
    strcpy(addr.sun_path, PHP_FPM_SOCKET);
    if (connect(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) { perror("fastcgi connect"); goto done; }
    if (fcgi_record(fd, 1, begin, sizeof(begin)) < 0) goto done;
    if (fcgi_param(fd, "SCRIPT_FILENAME", path) < 0 ||
        fcgi_param(fd, "REDIRECT_STATUS", "200") < 0 ||
        fcgi_param(fd, "GATEWAY_INTERFACE", "CGI/1.1") < 0) goto done;
    for (e = envp; e && *e; ++e) {
        const char *sep = strchr(*e, '=');
        char name[128]; size_t n;
        if (!sep) continue;
        n = (size_t)(sep - *e);
        if (n == 0 || n >= sizeof(name)) goto done;
        memcpy(name, *e, n); name[n] = '\0';
        if (!strcmp(name, "SCRIPT_FILENAME") || !strcmp(name, "REDIRECT_STATUS")) continue;
        if (fcgi_param(fd, name, sep + 1) < 0) goto done;
    }
    if (fcgi_record(fd, 4, NULL, 0) < 0) goto done;
    remain = body_len;
    while (remain) {
        size_t chunk = remain < sizeof(buf) ? remain : sizeof(buf);
        ssize_t r = read(STDIN_FILENO, buf, chunk);
        if (r < 0 && errno == EINTR) continue;
        if (r <= 0 || fcgi_record(fd, 5, buf, (size_t)r) < 0) goto done;
        remain -= (size_t)r;
    }
    if (fcgi_record(fd, 5, NULL, 0) < 0) goto done;
    for (;;) {
        size_t len, pad;
        if (fcgi_read_all(fd, header, sizeof(header)) < 0) goto done;
        if (header[0] != 1 || header[2] != 0 || header[3] != 1) goto done;
        len = ((size_t)header[4] << 8) | header[5]; pad = header[6];
        if (header[1] != 6 && header[1] != 7 && header[1] != 3) goto done;
        while (len) {
            size_t chunk = len < sizeof(buf) ? len : sizeof(buf);
            if (fcgi_read_all(fd, buf, chunk) < 0) goto done;
            if (header[1] == 6) {
                output_started = 1;
                if (fcgi_write_all(STDOUT_FILENO, buf, chunk) < 0) goto done;
            }
            len -= chunk;
        }
        while (pad) {
            size_t chunk = pad < sizeof(buf) ? pad : sizeof(buf);
            if (fcgi_read_all(fd, buf, chunk) < 0) goto done;
            pad -= chunk;
        }
        if (header[1] == 3) { result = 0; break; }
    }
done:
    if (fd >= 0) close(fd);
    if (result < 0 && !output_started)
        { const char *msg = "Status: 502 Bad Gateway\r\nContent-Type: text/plain\r\n\r\nPHP-FPM unavailable\n";
          (void)fcgi_write_all(STDOUT_FILENO, msg, strlen(msg)); }
    return result;
}
#endif
