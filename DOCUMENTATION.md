# thttpd 2.26-L2K — Unified Documentation

This file consolidates the original README, TODO, Markdown documentation, and explanatory .txt files from this source archive. The original text of each document is preserved below, including any historical or conflicting statements. Each section is labelled with its original filename.

## Contents

1. [README](#document-1)
2. [CENTRAL_CONFIGURATION.md](#document-2)
3. [RUNTIME_CONFIG_TESTS.md](#document-3)
4. [IMPLEMENTATION_STATUS.md](#document-4)
5. [TODO](#document-5)
6. [SECURITY_CHANGELOG.md](#document-6)
7. [SECURITY_AUDIT.md](#document-7)
8. [SECURITY_AUDIT_UPDATE.md](#document-8)
9. [DDOS_README.md](#document-9)
10. [TLS_README.md](#document-10)
11. [PHP_FASTCGI_EXPERIMENTAL.md](#document-11)
12. [FASTCGI_GET_FIX.md](#document-12)
13. [PHP_TEST_RESULTS.md](#document-13)
14. [BUILD-L2K.txt](#document-14)
15. [PRIVILEGE_HARDENING.txt](#document-15)
16. [IPV6_COMPATIBILITY_UPDATE.txt](#document-16)
17. [IPV6_REPAIR_NOTES.txt](#document-17)

---

<a id="document-1"></a>
## Document 1: `README`

             thttpd - tiny/turbo/throttling HTTP server
                    version 2.26

thttpd is a simple, small, portable, fast, and secure HTTP server.

Simple: It handles only the minimum necessary to implement HTTP/1.1.

Small: See the size comparison chart at
http://www.acme.com/software/thttpd/notes.html#sizes.  It also has a
very small run-time size, since it does not fork and is very careful about
memory allocation.

Portable: It compiles cleanly on FreeBSD 2.x/3.x, SunOS 4.1.x, Solaris 2.x,
BSD/OS 2.x, Linux 1.2.x, OSF/1 (on a 64-bit Alpha), and no doubt many others.
It also supports epoll, kqueue, devpoll, poll, select.

Fast: In typical use it's about as fast as the best full-featured servers
(Apache, NCSA, Netscape).  Under extreme load it's much faster.

Secure: It goes to great lengths to protect the web server machine
against attacks and breakins from other sites.

It also has one extremely useful feature (URL-traffic-based throttling) that
no other server currently has. Plus, it supports IPv6 out of the box, no patching required. 

USAGE
thttpd [-C configfile] [-p port] [-d dir] [-dd data_dir] [-r|-nor] [-s|-nos] [-v|-nov] [-g|-nog] [-u user] [-c cgipat] [-t throttles] [-h host] [-l logfile] [-i pidfile] [-T charset] [-P P3P] [-M maxage] [-V] [-D]  

OPTIONS

-C
    Specifies a config-file to read. All options can be set either by command-line flags or in the config file. See below for details. 
-p
    Specifies an alternate port number to listen on. The default is 80. The config-file option name for this flag is "port", and the config.h option is DEFAULT_PORT. 
-d
    Specifies a directory to chdir() to at startup. This is merely a convenience - you could just as easily do a cd in the shell script that invokes the program. The config-file option name for this flag is "dir", and the config.h options are , . 
-r
    Do a chroot() at initialization time, restricting file access to the program's current directory. If -r is the compiled-in default, then -nor disables it. See below for details. The config-file option names for this flag are "chroot" and "nochroot", and the config.h option is ALWAYS_CHROOT. 
-dd
    Specifies a directory to chdir() to after chrooting. If you're not chrooting, you might as well do a single chdir() with the -d flag. If you are chrooting, this lets you put the web files in a subdirectory of the chroot tree, instead of in the top level mixed in with the chroot files. The config-file option name for this flag is "data_dir". 
-nos
    Don't do explicit symbolic link checking. Normally, thttpd explicitly expands any symbolic links in filenames, to check that the resulting path stays within the original document tree. If you want to turn off this check and save some CPU time, you can use the -nos flag, however this is not recommended. Note, though, that if you are using the chroot option, the symlink checking is unnecessary and is turned off, so the safe way to save those CPU cycles is to use chroot. The config-file option names for this flag are "symlinkcheck" and "nosymlinkcheck". 
-v
    Do el-cheapo virtual hosting. If -v is the compiled-in default, then -nov disables it. See below for details. The config-file option names for this flag are "vhost" and "novhost", and the config.h option is ALWAYS_VHOST. 
-g
    Use a global passwd file. This means that every file in the entire document tree is protected by the single .htpasswd file at the top of the tree. Otherwise the semantics of the .htpasswd file are the same. If this option is set but there is no .htpasswd file in the top-level directory, then thttpd proceeds as if the option was not set - first looking for a local .htpasswd file, and if that doesn't exist either then serving the file without any password. If -g is the compiled-in default, then -nog disables it. The config-file option names for this flag are "globalpasswd" and "noglobalpasswd", and the config.h option is ALWAYS_GLOBAL_PASSWD. 
-u
    Specifies what user to switch to after initialization when started as root. The default is "nobody". The config-file option name for this flag is "user", and the config.h option is DEFAULT_USER. 
-c
    Specifies a wildcard pattern for CGI programs, for instance "**.cgi" or "/cgi-bin/*". See below for details. The config-file option name for this flag is "cgipat", and the config.h option is CGI_PATTERN. 
-t
    Specifies a file of throttle settings. See below for details. The config-file option name for this flag is "throttles". 
-h
    Specifies a hostname to bind to, for multihoming. The default is to bind to all hostnames supported on the local machine. See below for details. The config-file option name for this flag is "host", and the config.h option is SERVER_NAME. 
-l
    Specifies a file for logging. If no -l argument is specified, thttpd logs via syslog(). If "-l /dev/null" is specified, thttpd doesn't log at all. The config-file option name for this flag is "logfile". 
-i
    Specifies a file to write the process-id to. If no file is specified, no process-id is written. You can use this file to send signals to thttpd. See below for details. The config-file option name for this flag is "pidfile". 
-T
    Specifies the character set to use with text MIME types. The default is UTF-8. The config-file option name for this flag is "charset", and the config.h option is DEFAULT_CHARSET. 
-P
    Specifies a P3P server privacy header to be returned with all responses. See http://www.w3.org/P3P/ for details. Thttpd doesn't do anything at all with the string except put it in the P3P: response header. The config-file option name for this flag is "p3p". 
-M
    Specifies the number of seconds to be used in a "Cache-Control: max-age" header to be returned with all responses. An equivalent "Expires" header is also generated. The default is no Cache-Control or Expires headers, which is just fine for most sites. The config-file option name for this flag is "max_age". 
-V
    Shows the current version info. 
-D
    This was originally just a debugging flag, however it's worth mentioning because one of the things it does is prevent thttpd from making itself a background daemon. Instead it runs in the foreground like a regular program. This is necessary when you want to run thttpd wrapped in a little shell script that restarts it if it exits. 

CONFIG-FILE

All the command-line options can also be set in a config file. One advantage of using a config file is that the file can be changed, and thttpd will pick up the changes with a restart. 

The syntax of the config file is simple, a series of "option" or "option=value" separated by whitespace. The option names are listed above with their corresponding command-line flags. 

CHROOT

chroot() is a system call that restricts the program's view of the filesystem to the current directory and directories below it. It becomes impossible for remote users to access any file outside of the initial directory. The restriction is inherited by child processes, so CGI programs get it too. This is a very strong security measure, and is recommended. The only downside is that only root can call chroot(), so this means the program must be started as root. However, the last thing it does during initialization is to give up root access by becoming another user, so this is safe. 

The program can also be compile-time configured to always do a chroot(), without needing the -r flag. 

Note that with some other web servers, such as NCSA httpd, setting up a directory tree for use with chroot() is complicated, involving creating a bunch of special directories and copying in various files. With thttpd it's a lot easier, all you have to do is make sure any shells, utilities, and config files used by your CGI programs and scripts are available. If you have CGI disabled, or if you make a policy that all CGI programs must be written in a compiled language such as C and statically linked, then you probably don't have to do any setup at all. 

However, one thing you should do is tell syslogd about the chroot tree, so that thttpd can still generate syslog messages. Check your system's syslodg man page for how to do this. In FreeBSD you would put something like this in /etc/rc.conf: 

 syslogd_flags="-l /usr/local/www/data/dev/log" 
Substitute in your own chroot tree's pathname, of course. Don't worry about creating the log socket, syslogd wants to do that itself. (You may need to create the dev directory.) In Linux the flag is -a instead of -l, and there may be other differences. 
Relevant config.h option: ALWAYS_CHROOT. 

CGI

thttpd supports the CGI 1.1 spec. 

In order for a CGI program to be run, its name must match the pattern specified either at compile time or on the command line with the -c flag. This is a simple shell-style filename pattern. You can use * to match any string not including a slash, or ** to match any string including slashes, or ? to match any single character. You can also use multiple such patterns separated by |. The patterns get checked against the filename part of the incoming URL. Don't forget to quote any wildcard characters so that the shell doesn't mess with them. 

Restricting CGI programs to a single directory lets the site administrator review them for security holes, and is strongly recommended. If there are individual users that you trust, you can enable their directories too. 

If no CGI pattern is specified, neither here nor at compile time, then CGI programs cannot be run at all. If you want to disable CGI as a security measure, that's how you do it, just comment out the patterns in the config file and don't run with the -c flag. 

Note: the current working directory when a CGI program gets run is the directory that the CGI program lives in. This isn't in the CGI 1.1 spec, but it's what most other HTTP servers do. 

Relevant config.h options: CGI_PATTERN, CGI_TIMELIMIT, CGI_NICE, CGI_PATH, CGI_LD_LIBRARY_PATH, CGIBINDIR. 

BASIC AUTHENTICATION

Basic Authentication is available as an option at compile time. If enabled, it uses a password file in the directory to be protected, called .htpasswd by default. This file is formatted as the familiar colon-separated username/encrypted-password pair, records delimited by newlines. The protection does not carry over to subdirectories. The utility program htpasswd(1) is included to help create and modify .htpasswd files. 
    When a requested path contains a symbolic link, authorization is checked
    against the resolved target path, not the location of the link.  Put the
    .htpasswd file in the target directory (or use global password protection)
    rather than relying on a password file beside the symlink.

Relevant config.h option: AUTH_FILE, 

THROTTLING

The throttle file lets you set maximum byte rates on URLs or URL groups. You can optionally set a minimum rate too. The format of the throttle file is very simple. A # starts a comment, and the rest of the line is ignored. Blank lines are ignored. The rest of the lines should consist of a pattern, whitespace, and a number. The pattern is a simple shell-style filename pattern, using ?/**/*, or multiple such patterns separated by |. 

The numbers in the file are byte rates, specified in units of bytes per second. For comparison, a v.90 modem gives about 5000 B/s depending on compression, a double-B-channel ISDN line about 12800 B/s, and a T1 line is about 150000 B/s. If you want to set a minimum rate as well, use number-number. 

Example: 


# throttle file for www.acme.com

**              2000-100000  # limit total web usage to 2/3 of our T1,
                             # but never go below 2000 B/s
**.jpg|**.gif   50000        # limit images to 1/3 of our T1
**.mpg          20000        # and movies to even less
jef/**          20000        # jef's pages are too popular
    

Throttling is implemented by checking each incoming URL filename against all of the patterns in the throttle file. The server accumulates statistics on how much bandwidth each pattern has accounted for recently (via a rolling average). If a URL matches a pattern that has been exceeding its specified limit, then the data returned is actually slowed down, with pauses between each block. If that's not possible (e.g. for CGI programs) or if the bandwidth has gotten way larger than the limit, then the server returns a special code saying 'try again later'. 

The minimum rates are implemented similarly. If too many people are trying to fetch something at the same time, throttling may slow down each connection so much that it's not really useable. Furthermore, all those slow connections clog up the server, using up file handles and connection slots. Setting a minimum rate says that past a certain point you should not even bother - the server returns the 'try again later" code and the connection isn't even started. 

There is no provision for setting a maximum connections/second throttle, because throttling a request uses as much cpu as handling it, so there would be no point. There is also no provision for throttling the number of simultaneous connections on a per-URL basis. However you can control the overall number of connections for the whole server very simply, by setting the operating system's per-process file descriptor limit before starting thttpd. Be sure to set the hard limit, not the soft limit. 

MULTIHOMING

Multihoming means using one machine to serve multiple hostnames. For instance, if you're an internet provider and you want to let all of your customers have customized web addresses, you might have www.joe.acme.com, www.jane.acme.com, and your own www.acme.com, all running on the same physical hardware. This feature is also known as "virtual hosts". There are three steps to setting this up. 

One, make DNS entries for all of the hostnames. The current way to do this, allowed by HTTP/1.1, is to use CNAME aliases, like so: 


www.acme.com IN A 192.100.66.1
www.joe.acme.com IN CNAME www.acme.com
www.jane.acme.com IN CNAME www.acme.com
    

However, this is incompatible with older HTTP/1.0 browsers. If you want to stay compatible, there's a different way - use A records instead, each with a different IP address, like so: 


www.acme.com IN A 192.100.66.10
www.joe.acme.com IN A 192.100.66.200
www.jane.acme.com IN A 192.100.66.201
    

This is bad because it uses extra IP addresses, a somewhat scarce resource. But if you want people with older browsers to be able to visit your sites, you still have to do it this way. 

Step two. If you're using the modern CNAME method of multihoming, then you can skip this step. Otherwise, using the older multiple-IP-address method you must set up IP aliases or multiple interfaces for the extra addresses. You can use ifconfig(8)'s alias command to tell the machine to answer to all of the different IP addresses. Example: 


ifconfig le0 www.acme.com
ifconfig le0 www.joe.acme.com alias
ifconfig le0 www.jane.acme.com alias
    

If your OS's version of ifconfig doesn't have an alias command, you're probably out of luck (but see the notes). 

Third and last, you must set up thttpd to handle the multiple hosts. The easiest way is with the -v flag, or the ALWAYS_VHOST config.h option. This works with either CNAME multihosting or multiple-IP multihosting. What it does is send each incoming request to a subdirectory based on the hostname it's intended for. All you have to do in order to set things up is to create those subdirectories in the directory where thttpd will run. With the example above, you'd do like so: 


mkdir www.acme.com www.joe.acme.com www.jane.acme.com
    

If you're using old-style multiple-IP multihosting, you should also create symbolic links from the numeric addresses to the names, like so: 


ln -s www.acme.com 192.100.66.1
ln -s www.joe.acme.com 192.100.66.200
ln -s www.jane.acme.com 192.100.66.201
    

This lets the older HTTP/1.0 browsers find the right subdirectory. 

There's an optional alternate step three if you're using multiple-IP multihosting: run a separate thttpd process for each hostname, using the -h flag to specify which one is which. This gives you more flexibility, since you can run each of these processes in separate directories, with different throttle files, etc. Example: 


thttpd -r -d /usr/www -h www.acme.com
thttpd -r -d /usr/www/joe -u joe -h www.joe.acme.com
thttpd -r -d /usr/www/jane -u jane -h www.jane.acme.com
    

But remember, this multiple-process method does not work with CNAME multihosting - for that, you must use a single thttpd process with the -v flag. 

CUSTOM ERRORS

thttpd lets you define your own custom error pages for the various HTTP errors. There's a separate file for each error number, all stored in one special directory. The directory name is "errors", at the top of the web directory tree. The error files should be named "errNNN.html", where NNN is the error number. So for example, to make a custom error page for the authentication failure error, which is number 401, you would put your HTML into the file "errors/err401.html". If no custom error file is found for a given error number, then the usual built-in error page is generated. 

If you're using the virtual hosts option, you can also have different custom error pages for each different virtual host. In this case you put another "errors" directory in the top of that virtual host's web tree. thttpd will look first in the virtual host errors directory, and then in the server-wide errors directory, and if neither of those has an appropriate error file then it will generate the built-in error. 

NON-LOCAL REFERERS

Sometimes another site on the net will embed your image files in their HTML files, which basically means they're stealing your bandwidth. You can prevent them from doing this by using non-local referer filtering. With this option, certain files can only be fetched via a local referer. The files have to be referenced by a local web page. If a web page on some other site references the files, that fetch will be blocked. There are three config-file variables for this feature: 
urlpat A wildcard pattern for the URLs that should require a local referer. This is typically just image files, sound files, and so on. For example: 
 urlpat=**.jpg|**.gif|**.au|**.wav 
For most sites, that one setting is all you need to enable referer filtering. noemptyreferers By default, requests with no referer at all, or a null referer, or a referer with no apparent hostname, are allowed. With this variable set, such requests are disallowed. localpat A wildcard pattern that specifies the local host or hosts. This is used to determine if the host in the referer is local or not. If not specified it defaults to the actual local hostname. 
SYMLINKS

thttpd is very picky about symbolic links. Before delivering any file, it first checks each element in the path to see if it's a symbolic link, and expands them all out to get the final actual filename. Along the way it checks for things like links with ".." that go above the server's directory, and absolute symlinks (ones that start with a /). These are prohibited as security holes, so the server returns an error page for them. This means you can't set up your web directory with a bunch of symlinks pointing to individual users' home web directories. Instead you do it the other way around - the user web directories are real subdirs of the main web directory, and in each user's home dir there's a symlink pointing to their actual web dir. 

The CGI pattern is also affected - it gets matched against the fully-expanded filename. So, if you have a single CGI directory but then put a symbolic link in it pointing somewhere else, that won't work. The CGI program will be treated as a regular file and returned to the client, instead of getting run. This could be confusing. 

PERMISSIONS

thttpd is also picky about file permissions. It wants data files (HTML, images) to be world readable. Readable by the group that the thttpd process runs as is not enough - thttpd checks explicitly for the world-readable bit. This is so that no one ever gets surprised by a file that's not set world-readable and yet somehow is readable by the HTTP server and therefore the *whole* world. 

The same logic applies to directories. As with the standard Unix "ls" program, thttpd will only let you look at the contents of a directory if its read bit is on; but as with data files, this must be the world-read bit, not just the group-read bit. 

thttpd also wants the execute bit to be *off* for data files. A file that is marked executable but doesn't match the CGI pattern might be a script or program that got accidentally left in the wrong directory. Allowing people to fetch the contents of the file might be a security breach, so this is prohibited. Of course if an executable file *does* match the CGI pattern, then it just gets run as a CGI. 

In summary, data files should be mode 644 (rw-r--r--), directories should be 755 (rwxr-xr-x) if you want to allow indexing and 711 (rwx--x--x) to disallow it, and CGI programs should be mode 755 (rwxr-xr-x) or 711 (rwx--x--x). 

LOGS

thttpd does all of its logging via syslog(3). The facility it uses is configurable. Aside from error messages, there are only a few log entry types of interest, all fairly similar to CERN Common Log Format: 


Aug  6 15:40:34 acme thttpd[583]: 165.113.207.103 - - "GET /file" 200 357
Aug  6 15:40:43 acme thttpd[583]: 165.113.207.103 - - "HEAD /file" 200 0
Aug  6 15:41:16 acme thttpd[583]: referer http://www.acme.com/ -> /dir
Aug  6 15:41:16 acme thttpd[583]: user-agent Mozilla/1.1N
    

The package includes a script for translating these log entries info CERN-compatible files. Note that thttpd does not translate numeric IP addresses into domain names. This is both to save time and as a minor security measure (the numeric address is harder to spoof). 

Relevant config.h option: LOG_FACILITY. 

If you'd rather log directly to a file, you can use the -l command-line flag. But note that error messages still go to syslog. 

SIGNALS

thttpd handles a couple of signals, which you can send via the standard Unix kill(1) command: 
INT,TERM These signals tell thttpd to shut down immediately. Any requests in progress get aborted. USR1 This signal tells thttpd to shut down as soon as it's done servicing all current requests. In addition, the network socket it uses to accept new connections gets closed immediately, which means a fresh thttpd can be started up immediately. USR2 This signal tells thttpd to generate the statistics syslog messages immediately, instead of waiting for the regular hourly update. HUP This signal tells thttpd to close and re-open its (non-syslog) log file, for instance if you rotated the logs and want it to start using the new one. This is a little tricky to set up correctly, for instance if you are using chroot() then the log file must be within the chroot tree, but it's definitely doable. 

See the manual entry for more details.  See the INSTALL file for
configuration and installation instructions.  Check the web page
(http://www.acme.com/software/thttpd/) for updates, or add yourself to
the mailing list by sending a "subscribe" to thttpd-announce-request@mail.acme.com.

Comments to:
    Jef Poskanzer  jef@mail.acme.com  http://www.acme.com/jef/

---

<a id="document-2"></a>
## Document 2: `CENTRAL_CONFIGURATION.md`

# Single runtime configuration file

Edit **`thttpd.conf`** and start the daemon with `./thttpd -C /absolute/path/thttpd.conf -D` (remove `-D` to daemonise). No rebuild is required for the supported settings. Command-line arguments processed **after** `-C` override those values.

The same file can configure the optional TLS frontend: `./thttpd-tls -f /absolute/path/thttpd.conf`. The TLS frontend is built only when the optional OpenSSL build is enabled; it still runs as a separate process. TLS keys `tls_cert`, `tls_key`, `tls_port`, `tls_backend_port`, `tls_listen`, `tls_user` are supported. TLS command-line values are processed first and the config file overrides them.

Runtime keys cover the legacy thttpd options, `php_enabled`, `php_fpm_socket`, `php_max_request_seconds`, `php_max_request_body_bytes`, DDoS toggles and limits, CGI hardening toggle and resource limits, and TLS frontend settings. Numeric values are nonnegative decimal integers; invalid runtime values are rejected. Changes take effect on process restart, **not** live reload.

**Still fixed at build time:** support for OpenSSL itself, the size of the DDoS IP tracking table (1024), the compiled FastCGI handler and existing upstream compile-time feature switches. `php_max_concurrent_requests` was a previously advertised but unenforced setting and has not been represented as an operational runtime limit. The PHP source disclosure guard remains active when PHP is disabled. The FastCGI integration has not been validated with a real PHP-FPM/WordPress stack.

Ensure the PHP-FPM socket is accessible to the daemon user and keep certificates/private keys outside the document root.

---

<a id="document-3"></a>
## Document 3: `RUNTIME_CONFIG_TESTS.md`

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

---

<a id="document-4"></a>
## Document 4: `IMPLEMENTATION_STATUS.md`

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

---

<a id="document-5"></a>
## Document 5: `TODO`

- [x] Optional OpenSSL HTTPS frontend: configure --with-openssl builds thttpd-tls; HTTP-only remains default. Basic TLS 1.2/1.3 requests tested over loopback; IPv6 listener accepts connections. See TLS_README.md.
- [ ] HTTPS production validation: load tests, TLS/CGI HTTPS-environment semantics, IPv6 runtime checks, portability and external security review.

TODO STATUS KEY: [x] verified implemented in this source snapshot; [ ] not verified as complete.
Unchecked items remain open or require further investigation.

- - - - - - - - - - high priority - - - - - - - - - -

[ ] IPv6 not working right.

[ ] Problem with ACME News downloads.  PATH_INFO interferes with the authorization.

[ ] Why is the client's IP address showing up in paths?

[ ] Fetches with numeric IP addresses and no Host: header are screwing up the
vhost code?
143.90.193.229 - - [06/Apr/2000:09:21:34 -0700] "GET /209.133.38.22/software/thttpd/ HTTP/1.0" 200 12093 "http://www.dbphotography.demon.co.uk/index.html" "Mozilla/1.22 (compatible; MSIE 2.0; Windows 95)"
143.90.193.229 - - [06/Apr/2000:09:21:37 -0700] "GET /143.90.193.229/software/thttpd/anvil_thttpd.gif HTTP/1.0" 403 - "http://www.acme.com/software/thttpd/" "Mozilla/1.22 (compatible; MSIE 2.0; Windows 95)"

[x] Have directory indexing skip files that start with dot?  Except ..?
    Verified in libhttpd.c directory listing loop.
In libhttpd.c:
+               if (*(de->d_name) == '.' && *(de->d_name+1) != '.')
+                   continue;
                namlen = NAMLEN(de);

[ ] Add comment on INDEX_NAMES that it should be simple filenames only.

[ ] The error page generated for non-local referers should include the
original URL as an active link.

[x] Make open in mmc.c use O_NONBLOCK flag, to prevent DOS attack via
a named pipe?
    Verified O_RDONLY | O_NONBLOCK in mmc.c.

- - - - - - - - - - later - - - - - - - - - -

[ ] Document how symlinks interact with .htpasswd - authorization is checked
on the result of the symlink, and not the origin.

[ ] SIGHUP log re-opening doesn't work if you started as root.

[ ] Change redirect to put the Refresh command in the HTTP headers, instead of
a META tag.

[x] Add TCP_NODELAY, but after CGIs get spawned.
    Verified setsockopt(TCP_NODELAY) after httpd_start_request() in thttpd.c.

[ ] Add stat cache?  1 minute expiry?

[ ] Ifdef the un-close-on-exec CGI thing for Linux only.

[ ] Add keep-alives, via a new state in thttpd.c.

- - - - - - - - - - someday - - - - - - - - - -

[ ] The special world-permissions checking is probably bogus.  For one
thing, it doesn't handle restrictive permissions on parent directories
properly.  It should probably just go away.

[ ] redirect should interpret a path with a trailing / as /index.html

[ ] ssi should change $cwd to the source document's location.

[ ] Allow .throttle files in individual directories.

[ ] Log-digesting scripts.

[ ] Config web page.
    Common errors:
	Not realizing that -c overrides CGI_PATTERN instead of augmenting it.
	Using a directory name for the -c pattern.

- - - - - - - - - - 3.x - - - - - - - - - -

[ ] Tasklets re-write.

- - - - - - - - - - general - - - - - - - - - -

Release process:
  - update version number in version.h README INSTALL and
    contrib/redhat-rpm/thttpd.spec
  - do a tdiff and update the local installation
  - do an rcstreeinfo, and check in all files
  - make tar
  - mv it to ..
  - update version number in ../thttpd.html
  - update ~acmeweb/updates.html
  - mail announcement to thttpd-announce

- - - - - - - L2K application-level abuse mitigation - - - - - - -

[x] Compile-time settings in ddos_config.h (DDOS_ENABLED and thresholds).
[x] Bounded IPv4/IPv6 per-client connection admission and 60-second rate windows.
[x] Global HTTP connection admission cap and TLS child cap.
[x] Read timeout and maximum request-header buffer cap in HTTP server.
[x] TLS handshake deadline and admission checks in optional TLS frontend.
[x] Temporary client cooldown and bounded tracking tables.
[ ] Dedicated HTTP 429 response on rejection (currently drops TCP connection).
[ ] Comprehensive load tests, IPv6 tests, CGI tests, and security review.
[ ] Network-level volumetric DDoS protection (requires upstream filtering).

- - - - - - - L2K local resource / privilege hardening - - - - - - -

[x] Optional compile-time CGI CPU, address-space, output-file and descriptor limits.
[x] Linux CGI no_new_privs (fail closed if prctl fails).
[x] Example systemd service with service-wide resource limits and sandboxing.
[ ] End-to-end CGI compatibility tests and systemd deployment verification.
[ ] Per-CGI process-tree containment and memory accounting (use cgroups/systemd).
[ ] Comprehensive local privilege-escalation security audit.

[~] Experimental PHP-FPM FastCGI bridge with Unix socket, GET/POST forwarding and socket timeouts; real PHP-FPM tests outstanding.
[x] Prevent .php source files being served as static content (fail-closed).

[x] Extend static PHP source-disclosure guard to mixed-case and common PHP suffix variants.
[~] FastCGI request/response framing added; WordPress permalink routing and integration testing remain outstanding.
[ ] Test PHP GET/POST/uploads/cookies/permalinks with PHP-FPM, MariaDB and WordPress.

[ ] Verify PHP-FPM integration against a real PHP-FPM service and WordPress.
[ ] Diagnose PHP empty-response regression and harden FastCGI streaming/timeouts.

[x] Fix absent Content-Length sentinel causing PHP GET requests to return 502 (mock FastCGI GET verified 2026-11-28).
[ ] Validate PHP-FPM integration with a real PHP-FPM service and WordPress installation.
[ ] Test FastCGI POST, uploads, path-info, error handling, timeouts, and HTTPS end-to-end.

---

<a id="document-6"></a>
## Document 6: `SECURITY_CHANGELOG.md`

# thttpd — consolidated changelog from original source ZIP

**Comparison:** `thttpd-master.zip` (original supplied archive) → `thttpd-auth-cache-incremental.zip` (latest development archive).

**Date:** 27 November 2026. This report was derived from a direct comparison of the two ZIP archives, not just prior conversation summaries. All source changes are included in the accompanying unified patch. The latest archive also contains generated build artifacts; these are not intentional source-code changes.

Original ZIP SHA-256: `0cbea5e126c977d0730e5b38bccd3a388e4be67feddfbab445cab70cf338a236`  
Latest ZIP SHA-256: `6988262f91de6edaeea9f531699be81744e6018948052dcbaefc8366ee536a89`

## Summary

- HTTP request framing validation, encoded-NUL rejection and hostname validation were tightened.
- Basic authentication input checks and password-cache invalidation were strengthened.
- Overlapping string copies were changed to `memmove` in request and configuration paths.
- CGI redirect bounds, header handling and directory redirect behavior were changed.
- Directory listings, file mapping and certain platform compatibility paths were hardened.
- Documentation and generated build files were also changed.

## Detailed source-code changes

### 1. `libhttpd.c` — HTTP parsing and URL processing
- Added `<stdint.h>` for `SIZE_MAX`.
- Reject raw NUL bytes in the request buffer.
- Reject `%00` encoded NULs in URLs before decoding.
- Check that percent escapes have both hexadecimal digits before decoding.
- Reject obsolete folded headers, header lines without a colon, and invalid header-name characters.
- Reject `Transfer-Encoding` requests rather than treating unsupported chunked bodies as ordinary requests.
- Reject duplicate `Content-Length` fields; require a valid unsigned decimal value with range checking rather than using `atol`.
- Reject duplicate `Host` fields. Validate hostname characters, length, dot placement, and optional numeric port suffixes. Validate bracketed IPv6 literals with `inet_pton` when IPv6 is compiled in.
- Apply hostname validation to absolute-form request targets as well as Host header values.
- Replace overlapping `strcpy` calls with `memmove` during CGI pattern normalization, URL/path cleanup, and IPv4-mapped address text normalization.

### 2. `libhttpd.c` — Basic authentication
- Reject invalid or zero-length Base64 decoded credentials and embedded decoded NUL bytes.
- Check `crypt()` results for NULL before comparing password hashes; compute the hash once per check.
- Avoid indexing before the start of an empty password-file line.
- Extend cached-password-file identity checks from modification time to also include change time, file size, inode and device; store these fields on successful authentication.
- **Limit:** This remains a single-entry authentication cache and is not a complete race-resistant authentication redesign.

### 3. `libhttpd.c` — directory listing, CGI and portability
- Omit dot-prefixed names from automatically generated directory listings, except `..`.
- Avoid calling `qsort` unless at least two directory entries exist.
- Restrict the CGI descriptor close-on-exec workaround to Linux.
- Replace a legacy `sigset` call with `signal` in a CGI-related signal reset.
- Replace an unbounded `vsprintf` fallback with `vsnprintf`.
- Guard IPv4-mapped IPv6 address handling with an address-family check.

### 4. `thttpd.c` — main server
- Replace overlapping string copies in log-path handling and throttle-pattern normalization with `memmove`.
- Replace `sigset` calls with `signal` in the relevant compile-time branch for modern Linux compatibility.
- Include `<netinet/tcp.h>` and enable `TCP_NODELAY` on a connection after request dispatch to reduce response latency.
- **Important:** `TCP_NODELAY` is not HTTP keep-alive; persistent connection management has not been implemented.

### 5. `mmc.c` — memory-mapped file handling
- Open files using `O_RDONLY | O_NONBLOCK`.
- After opening, call `fstat` and reject non-regular files or files whose device, inode or size differs from the prior `stat` result.
- Close the descriptor on validation failure.
- **Limit:** This is a targeted race-hardening measure, not a full race-free filesystem permissions architecture.

### 6. `cgi-src/redirect.c` — CGI redirect helper
- Add a `Refresh: 0; url=...` response header alongside the existing redirect header.
- Apply width limits to redirect-map `sscanf` fields.
- Reject CR/LF characters in redirect targets and wildcard suffixes before constructing response headers.
- Bound wildcard suffix concatenation to prevent exceeding the redirect destination buffer.
- Append `index.html` to configured redirect destinations ending in `/` when there is sufficient space.
- **Behavior change:** The redirect helper now sends an additional `Refresh` header and directory targets are rewritten to an index filename.

### 7. `cgi-src/ssi.c` — server-side includes
- Free `dirname` when allocation of `authname` fails, closing an allocation-error memory leak.

### 8. `config.h`, `README`, `INSTALL`
- `config.h`: clarify that `INDEX_NAMES` entries must be simple filenames without slash or `..` components. This is a comment change, not a runtime validator.
- `README`: document Basic authentication behavior for symlinks and resolved target directories.
- `INSTALL`: replaced or regenerated generic Autotools installation instructions; this is documentation/tooling churn rather than a server security fix.

## File-by-file change counts

These counts cover the compared tracked source/document files, not autogenerated build outputs.

| File | Added lines | Removed lines |
|---|---:|---:|
| `libhttpd.c` | 169 | 25 |
| `thttpd.c` | 21 | 11 |
| `mmc.c` | 15 | 1 |
| `cgi-src/redirect.c` | 20 | 3 |
| `cgi-src/ssi.c` | 3 | 1 |
| `config.h` | 2 | 2 |
| `README` | 4 | 0 |
| `INSTALL` | 357 | 360 |

## Build and test evidence from development history

- Earlier development passes reported successful GCC builds of the main server and CGI helpers.
- Earlier targeted HTTP checks covered normal GET, encoded NULs, traversal attempts, malformed framing, and hostname handling.
- The previous local penetration test sent 122 targeted requests and did not observe a secret disclosure or server crash in those tests.
- The latest authentication-cache change was compiled, but its own status report explicitly says it has **not** received dedicated authentication integration testing, sanitizer testing or fuzzing.
- The direct archive comparison for this changelog does not itself establish that the latest binary is secure.

## Requested features still incomplete

| Feature | Status in latest archive |
|---|---|
| IPv6 | Partial validation fixes; no comprehensive dual-stack verification |
| Virtual hosts | Partial Host validation; mapping and symlink boundaries not fully verified |
| HTTP keep-alive | Not implemented |
| CGI | Targeted improvements only; comprehensive authorization/execution review outstanding |
| Authentication | Targeted input/cache improvements; full redesign and integration tests outstanding |
| Permissions redesign | Not implemented |
| Stat caching | Not implemented |
| Tasklet rewrite | Not implemented |

## Generated and non-source differences

The latest ZIP contains build/configuration outputs such as `Makefile`, `Makefile.in`, `configure`, `config.status`, `config.log`, `aclocal.m4`, `.deps`, object files, executables, and `.plist` files. These may reflect regeneration, compiler output or the environment used to build the project. They are **not** evidence that additional runtime features were implemented. The archive also adds security review documents and tests from intermediate work. The original upstream `ChangeLog` is not itself the consolidated record of this development session.

## Release assessment

**Not production certified.** The original-to-latest patch documents the changed source lines exactly. A complete audit still requires extensive sanitizer/fuzzer coverage, CGI and authentication integration testing, IPv6/virtual-host boundary tests, and architectural implementation and validation of the outstanding requested features.

---

<a id="document-7"></a>
## Document 7: `SECURITY_AUDIT.md`

# thttpd security review — 27 November 2026

## Scope and assurance
Reviewed the supplied 2015-era thttpd C source, including core request parsing, authentication, path handling, directory listing and CGI helper programs. Performed source inspection, targeted Clang static analysis, compilation, and limited HTTP/CGI smoke tests. **This is not a certified or exhaustive audit; security cannot be guaranteed.** No internet-facing deployment, sustained fuzzing, formal verification, third-party dependency/CVE inventory, or production configuration assessment was performed.

## Changes incorporated (including earlier hardening pass)
- Replace overlapping `strcpy` operations with `memmove` in several request/path manipulation sites (undefined-behavior avoidance).
- Reject percent-encoded NUL bytes in URL processing, including before path interpretation.
- Guard percent decoder against incomplete escape sequences.
- Reject malformed decoded Basic credentials containing embedded NULs or invalid decoded lengths.
- Check password hashing failures and compute `crypt()` only once per authentication check.
- Guard against empty password-file lines before checking their final character.
- Bound redirect configuration parsing with width-limited `sscanf`; prevent redirect destination buffer overflow on wildcard suffix concatenation.
- Reject CR/LF in wildcard suffixes and configured redirect targets before emitting CGI Location headers.
- Avoid passing a null directory-name pointer to `qsort` for an empty directory.
- Free allocated `dirname` when a later allocation fails in the SSI helper.
- Prior pass includes additional string and build compatibility edits; see `security-full.patch` for exact changes.

## Verification performed
- GCC `make -j2` main server: PASS.
- GCC CGI targets `redirect` and `ssi`: PASS.
- Clang static analyzer invoked on 9 C translation units. It flagged possible issues in `libhttpd.c` stream handling and allocation error paths; these require further investigation. Some static analyzer findings were fixed; the analyzer is not proof of absence of bugs.
- HTTP smoke tests on localhost: `/` -> 200, `/%00` -> 400, `/%2e%2e/etc/passwd` -> 404, `/missing` -> 404.
- Redirect CGI smoke tests: exact-match and wildcard redirects produced expected Location headers.

## Open risks / release blockers
1. **Unverified request parsing and filesystem safety:** Need systematic traversal, symlink, virtual-host, CGI, authentication, header, HTTP pipelining and large-request tests.
2. **CGI helpers and SSI:** Further scrutiny needed for HTML escaping, filesystem permissions, untrusted environment variables and script execution boundaries.
3. **Resource exhaustion:** Need large-input, high-concurrency and slow-client fuzz/load tests; memory limits and integer bounds need additional verification.
4. **Remaining Clang findings:** Potential stream-state issues in `libhttpd.c` and allocation-path cleanup; triage and reproduce before marking fixed.
5. **TLS and architecture:** thttpd is an old, minimalist HTTP server. HTTPS termination, process sandboxing, privilege dropping, least-privilege file access and modern HTTP request smuggling protections require deployment-level review.
6. **Build/test matrix:** Only the available Linux toolchain was used. Sanitizer runs, multiple architectures, CI regression suite and coverage-guided fuzzing remain undone.

## Recommended next steps
Do not deploy this build on the public internet based on this review alone. Run AddressSanitizer/UndefinedBehaviorSanitizer and libFuzzer/AFL++ harnesses on HTTP parsing and CGI; add regression tests for auth, encoded traversal, redirects, SSI and concurrency; review deployment config and update/replace outdated components where feasible.

---

<a id="document-8"></a>
## Document 8: `SECURITY_AUDIT_UPDATE.md`

# thttpd security review update — 27 November 2026

## Scope and limits
This is a further targeted hardening pass on the previously patched thttpd tree, not an exhaustive security certification. Review focused on the HTTP request parser, informed by prior local penetration testing. Existing fixes from SECURITY_AUDIT.md are retained. A complete audit of every code path, configuration, platform, CGI script, dependency, and runtime deployment has **not** been performed. No claim of zero vulnerabilities is made.

## Newly addressed
- Reject NUL bytes in raw HTTP request bytes rather than silently truncating header fields.
- Reject unsupported Transfer-Encoding request framing (including chunked), instead of accepting it without decoding.
- Reject duplicate Content-Length fields, negative/non-numeric/overflowing values and trailing junk; use checked unsigned parsing rather than atol().
- Reject obsolete folded headers and malformed header field names.

## Tests run
- `./configure && make -j2` on Linux/GCC: PASS.
- Local loopback tests: normal GET 200; duplicate Content-Length 400; chunked Transfer-Encoding 400; embedded NUL 400; negative Content-Length 400; folded header 400; encoded traversal did not expose a secret (404). See `audit-tests/test_http.py`.

## Outstanding risks and release blockers
- The server is an old HTTP implementation; a comprehensive source audit and independent security assessment are still necessary.
- HTTP parsing still needs protocol conformance review (e.g., request-line strictness, header limits, line endings, conflicting Host headers, proxy interactions).
- Full sanitizer-enabled tests, coverage-guided fuzzing, sustained concurrency/slow-client testing, CGI execution tests, authentication and authorization boundary tests, symlink race tests, and platform matrix have not been completed.
- Existing static analyzer warnings noted in SECURITY_AUDIT.md need triage.
- Reverse-proxy request smuggling and production configuration cannot be ruled out by these standalone loopback tests.
- Do not treat this release as safe for internet exposure without further independent review and a hardened deployment.

## Coding approach
Changes are small, localized and deliberately follow the existing C style. They are ordinary maintainable security fixes, with comments where the reason is not obvious. No claim is made about human authorship.

---

<a id="document-9"></a>
## Document 9: `DDOS_README.md`

# Compile-time abuse mitigation (L2K)

Edit `ddos_config.h` **before building**. `DDOS_ENABLED` defaults to `1`; set to `0` to compile without the new admission checks. All settings are C preprocessor constants. Rebuild after changes (`make clean && make`).

| Define | Default | Meaning |
| --- | ---: | --- |
| DDOS_MAX_CONNECTIONS_PER_IP | 20 | Concurrent TCP connections per source IP |
| DDOS_MAX_REQUESTS_PER_MINUTE | 60 | Accepted connections per IP per fixed 60-second window (one request per connection for legacy HTTP) |
| DDOS_MAX_TOTAL_CONNECTIONS | 512 | Overall HTTP active connections / TLS child ceiling (TLS frontend also retains its internal MAX_CHILDREN=128 cap) |
| DDOS_HEADER_TIMEOUT_SECONDS | 10 | HTTP reading inactivity timeout |
| DDOS_TLS_HANDSHAKE_TIMEOUT_SECONDS | 5 | TLS handshake deadline |
| DDOS_MAX_HEADER_BYTES | 16384 | Maximum HTTP read buffer bytes during header reception |
| DDOS_TEMPORARY_BLOCK_SECONDS | 60 | Cooldown after per-IP admission violation |
| DDOS_TRACKED_IPS | 1024 | Maximum per-process tracked IPs; new IPs are rejected when table is full |

The plain HTTP server and the optional TLS frontend maintain **separate** in-memory counters. The TLS frontend counts incoming connections rather than parsing encrypted HTTP requests. Both use the peer socket address, not `X-Forwarded-For`. IPv4-mapped IPv6 addresses may be represented differently than IPv4 addresses; normalize upstream if this matters. Rejections close the socket without a 429 response. Counters reset on restart; fixed windows are not distributed across replicas. In the HTTP server, the read timeout is inactivity-based, not a strict whole-header deadline. These are basic resource-abuse controls, not protection against a saturated network link or distributed botnet.

Build HTTP-only: `./configure --without-openssl && make`

Build optional HTTPS: `./configure --with-openssl && make`

Do not expose the TLS backend port publicly; bind the backend to loopback. Test against real traffic and tune limits for NAT/shared-IP clients before production deployment. No exhaustive stress/fuzz/security testing is claimed.

---

<a id="document-10"></a>
## Document 10: `TLS_README.md`

# Optional OpenSSL HTTPS for thttpd 2.26-L2K

## Architecture

OpenSSL is **disabled by default**. `--with-openssl` builds a separate
`thttpd-tls` HTTPS frontend. It accepts TLS 1.2/1.3 connections and relays
HTTP bytes to an independently running thttpd process bound to **127.0.0.1**.
This intentionally does **not** modify the old event loop, CGI subprocesses,
SSI, or libhttpd's socket code. HTTPS is provided by the bundled frontend,
not by a native TLS socket inside the thttpd executable.

## Build

```sh
./configure --without-openssl  # default: HTTP only
make
# OR
./configure --with-openssl     # builds thttpd and thttpd-tls
make
```

`--with-openssl` requires OpenSSL development headers and libssl/libcrypto.
Run `make distclean` before switching configurations if needed.

## Run

Create a certificate and private key (for local testing only):

```sh
openssl req -x509 -newkey rsa:2048 -nodes -days 1 \
  -subj '/CN=localhost' -keyout /tmp/thttpd.key -out /tmp/thttpd.crt
```

In one terminal, start the **HTTP backend** on loopback only:

```sh
./thttpd -D -h 127.0.0.1 -p 8080 -d /srv/www -u nobody
```

In another, start the HTTPS frontend:

```sh
./thttpd-tls -C /tmp/thttpd.crt -K /tmp/thttpd.key -p 8443 -b 8080 -l :: -u nobody
curl -k https://localhost:8443/
```

Use a trusted certificate for deployment. Port 443 requires a privileged
bind or suitable service capability. Certificate/key files are loaded before
any root-to-user privilege drop. The frontend defaults to `nobody` when
started as root; non-root invocations retain their existing identity.

## Security and limitations

- Keep the backend on **127.0.0.1**, not a public interface. The TLS frontend
  connects only to IPv4 loopback. The frontend can listen on IPv4 or IPv6.
- Each TLS client uses a forked worker (up to 128 concurrent children),
  nonblocking SSL and bounded 32 KiB buffers per direction. There is a
  30-second inactivity timeout for handshakes and transfers.
- The frontend does not add or trust `X-Forwarded-*` headers. The HTTP backend
  does **not** know that the original client used HTTPS; CGI `HTTPS` variables,
  redirects, and absolute URL generation may therefore reflect HTTP rather
  than HTTPS. CGI/SSI data is transported, but HTTPS-specific CGI semantics
  are **not** implemented. Do not use this mode for applications that require
  a trustworthy HTTPS environment variable or secure-cookie detection.
- This is not HTTP/2, SNI virtual-host certificate selection, mutual TLS,
  OCSP stapling, or a full-featured reverse proxy.
- TLS is limited to TLS 1.2+; actual TLS 1.3 support depends on OpenSSL.
- Audit and load-test before public deployment; this frontend is newly added.

---

<a id="document-11"></a>
## Document 11: `PHP_FASTCGI_EXPERIMENTAL.md`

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

---

<a id="document-12"></a>
## Document 12: `FASTCGI_GET_FIX.md`

# FastCGI GET request fix

The legacy parser uses `(size_t)-1` for an absent `Content-Length`. Earlier FastCGI code treated this as a positive body length, rejecting all normal GET requests before connecting to the FastCGI socket.

The bridge now sets the body length only for POST requests with a present Content-Length. A local Unix-socket mock FastCGI server returned a successful HTTP 200 response from a running thttpd process after the fix.

PHP-FPM and WordPress are **not** installed or tested in this environment. The FastCGI bridge is still experimental. The configured socket path in `php_config.h` is a local test path and must be changed for deployment. Do not deploy this build as a production WordPress server without further validation.

---

<a id="document-13"></a>
## Document 13: `PHP_TEST_RESULTS.md`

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

---


---

<a id="document-14"></a>
## Document 14: `BUILD-L2K.txt`

```text
thttpd 2.26-L2K - building from source
========================================

Linux / Unix (with a C compiler, make, and required development libraries):

    ./configure
    make

For a custom installation prefix:

    ./configure --prefix=/usr/local
    make
    make install

Use ./configure --help to inspect supported configuration options.

The configure script is included in this archive and is executable on
Unix-like systems. You do not need to run autoconf or autoreconf to build
this release. If you edit configure.ac, regenerate the script using the
appropriate GNU Autotools tools before distributing it.

Verification performed: ./configure and make both succeeded on the
available Linux/GCC environment. Other platforms have not been tested.
```


---

<a id="document-15"></a>
## Document 15: `PRIVILEGE_HARDENING.txt`

```text
Privilege-drop hardening for thttpd 2.26-L2K

- Resolve supplementary groups with initgroups() before chroot(), while NSS files are accessible.
- Abort startup on initgroups() failure (LOG_CRIT).
- Set primary gid then uid; verify effective IDs after transition.
- Preserve -u username option and other existing configuration.
- Note: tests run on Linux only; additional platform testing recommended.
```


---

<a id="document-16"></a>
## Document 16: `IPV6_COMPATIBILITY_UPDATE.txt`

```text
thttpd 2.26-L2K - Additional IPv6 compatibility work

Changes:
- Accept bracketed IPv6 literals in the -h listening-host option by removing brackets before getaddrinfo().
- Preserve the original hostname for diagnostics and release temporary resolver memory.
- Avoid passing a NULL hostname to sockaddr-size error logging when listening on all interfaces.

Verified on Linux in this environment:
- autoreconf -fi, configure, make: PASS after restoring the distribution's config.h (which is not generated by configure).
- IPv6 loopback -h '[::1]': HTTP/1.1 200 OK.
- IPv6 loopback -h '::1': HTTP/1.1 200 OK.
- IPv4 loopback -h '127.0.0.1': HTTP/1.1 200 OK.

Not verified:
- macOS, FreeBSD, OpenBSD, NetBSD, Windows or other platforms.
- Scoped link-local addresses and interface identifiers; external routing, firewall and dual-stack edge cases.
- CGI, access control, virtual-host mappings, reverse proxies and IPv4-mapped addresses under varied deployments.
- Full fuzzing, sanitizer campaigns, long-duration or concurrency testing.

These changes are incremental; do not interpret as universal IPv6 compatibility.
```


---

<a id="document-17"></a>
## Document 17: `IPV6_REPAIR_NOTES.txt`

```text
thttpd 2.26-L2K - IPv6 repair notes

Implemented:
- Explicit IPV6_V6ONLY on IPv6 listening sockets, where supported, so IPv4 and IPv6 listeners can bind the same port independently.
- Fail the IPv6 listener cleanly if the v6-only socket option cannot be applied.
- Avoid NULL hostname formatting in getaddrinfo error paths when listening on all interfaces.
- Validate DNS hostname label lengths and leading/trailing hyphens, in addition to the earlier IPv6 literal and Host header checks.
- Restored the missing config.h from the original source distribution to make the integrated tree buildable.

Verification performed:
- autoreconf -fi; ./configure; make: PASS (GCC, Linux)
- Local HTTP/1.1 request via 127.0.0.1:18976: 200 OK
- Local HTTP/1.1 request via [::1]:18976: 200 OK
- Server banner: thttpd/2.26-L2K

Limits:
- This tests loopback dual-stack operation only. External network, IPv6 scope IDs, operating-system portability, CGI and virtual-host directory mapping require further testing.
- This does not implement HTTP keep-alive, tasklets or other unfinished features.
```
