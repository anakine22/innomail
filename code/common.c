#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include <openssl/err.h>

#include "common.h"

int connect_host(const char *host, const char *port)
{
    struct addrinfo hints, *result, *rp;
    int sfd, s;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM; /* IMAP/SMTP is TCP */
    hints.ai_protocol = 0;

    s = getaddrinfo(host, port, &hints, &result);
    if (s != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(s));
        return -1;
    }

    for (rp = result; rp != NULL; rp = rp->ai_next) {
        sfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sfd == -1)
            continue;

        if (connect(sfd, rp->ai_addr, rp->ai_addrlen) != -1)
            break; /* Success */

        close(sfd);
    }

    freeaddrinfo(result);

    if (rp == NULL) {
        fprintf(stderr, "Could not connect to %s:%s\n", host, port);
        return -1;
    }

    return sfd;
}

int mail_connect_tls(mail_session *sess, const char *host, const char *port)
{
    sess->sfd = connect_host(host, port);
    if (sess->sfd == -1)
        return -1;

    SSL_library_init();
    SSL_load_error_strings();

    sess->ctx = SSL_CTX_new(TLS_client_method());
    if (sess->ctx == NULL) {
        ERR_print_errors_fp(stderr);
        close(sess->sfd);
        return -1;
    }

    sess->ssl = SSL_new(sess->ctx);
    SSL_set_fd(sess->ssl, sess->sfd);
    SSL_set_tlsext_host_name(sess->ssl, host); /* SNI */

    if (SSL_connect(sess->ssl) != 1) {
        ERR_print_errors_fp(stderr);
        SSL_free(sess->ssl);
        SSL_CTX_free(sess->ctx);
        close(sess->sfd);
        return -1;
    }

    return 0;
}

void mail_close(mail_session *sess)
{
    SSL_shutdown(sess->ssl);
    SSL_free(sess->ssl);
    SSL_CTX_free(sess->ctx);
    close(sess->sfd);
}
