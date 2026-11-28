/* Compile-time local resource protection; edit before building. */
#ifndef THTTPD_LOCAL_SECURITY_CONFIG_H
#define THTTPD_LOCAL_SECURITY_CONFIG_H
/* Set to 0 to disable child resource limits and Linux no_new_privs. */
#define LOCAL_CGI_HARDENING 0
/* CPU time is not wall-clock time. Existing CGI_TIMELIMIT is the wall timer. */
#define LOCAL_CGI_CPU_SECONDS 20
#define LOCAL_CGI_ADDRESS_SPACE_BYTES (256UL * 1024UL * 1024UL)
#define LOCAL_CGI_FILE_SIZE_BYTES (16UL * 1024UL * 1024UL)
#define LOCAL_CGI_OPEN_FILES 64
#endif
