#include <stdio.h>
#include <stdlib.h>

#include "common.h"
#include "imap.h"

int main(int argc, char *argv[])
{
    mail_session sess;
    char cmd[BUF_SIZE * 2 + 32];
    char quser[BUF_SIZE], qpassword[BUF_SIZE];

    if (argc < 4) {
        fprintf(stderr, "Usage: %s host user password [port]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *host = argv[1];
    const char *user = argv[2];
    const char *password = argv[3];
    const char *port = (argc > 4) ? argv[4] : "993";

    if (mail_connect_tls(&sess, host, port) == -1)
        exit(EXIT_FAILURE);

    /* Server greeting */
    imap_commandSEND(sess.ssl, NULL);

    imap_quote(quser, sizeof(quser), user);
    imap_quote(qpassword, sizeof(qpassword), password);

    snprintf(cmd, sizeof(cmd), "a1 LOGIN %s %s\r\n", quser, qpassword);
    imap_commandSEND(sess.ssl, cmd);

    imap_commandSEND(sess.ssl, "a2 LIST \"\" \"*\"\r\n");

    imap_commandSEND(sess.ssl, "a3 LOGOUT\r\n");

    mail_close(&sess);

    exit(EXIT_SUCCESS);
}
