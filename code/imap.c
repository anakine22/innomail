#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "imap.h"
#include "common.h"

void imap_quote(char *out, size_t out_size, const char *in)
{
    size_t o = 0;

    out[o++] = '"';
    for (size_t i = 0; in[i] != '\0' && o + 3 < out_size; i++) {
        if (in[i] == '\\' || in[i] == '"')
            out[o++] = '\\';
        out[o++] = in[i];
    }
    out[o++] = '"';
    out[o] = '\0';
}

/*
* Fonction qui permet d'envoyer une commande IMAP et de recevoir la réponse
* Permet de gérer les erreurs SSL et de s'assurer que la réponse est complète 
* avant de la retourner.
* IN: SSL *ssl, const char *cmd
* OUT: char *buf (la réponse du serveur IMAP)
*/
char *imap_commandSEND(SSL *ssl, const char *cmd)
{
    char *buf = malloc(BUF_SIZE);
    buf[0] = '\0';  // Initialize the buffer to an empty string
    char tmp[BUF_SIZE];

    int n;

    if (cmd != NULL) {
        if (SSL_write(ssl, cmd, strlen(cmd)) <= 0) {
            fprintf(stderr, "SSL_write failed\n");
            buf = realloc(buf, strlen("cmd = NULL\n") + 1);
            sprintf(buf, "cmd = NULL\n");
            return buf;
        }
    }

    do
    {
        n = SSL_read(ssl, tmp, BUF_SIZE - 1);

        if (n <= 0) {
            fprintf(stderr, "SSL_read failed\n");
            static char *message = "SSL_read failed\n";
            buf = realloc(buf, strlen(message) + 1);

            sprintf(buf, "%s",message);

            return buf;
        }
        tmp[n] = '\0';
        buf = realloc(buf, strlen(buf) + strlen(tmp) + 1);
        strcat(buf, tmp);
    }
    while(strstr(buf, "\r\n") == NULL);


    printf("%s", buf);

    return buf;
}

int imap_command(imap_session *imap_session_init, imap_cmd_type cmd_type)
{
    char cmd_buf[BUF_SIZE];
    char tag_ok[32];
    char *result;
    const char *cmd_name = CMD_Linker[cmd_type];
    int tag;

    if (cmd_name == NULL) {
        fprintf(stderr, "Unknown IMAP command type: %d\n", cmd_type);
        return -1;
    }

    /* On garde la valeur du tag utilisee pour CETTE commande avant de
       l'incrementer, pour pouvoir la retrouver dans la reponse. */
    tag = imap_session_init->tag_counter++;
    snprintf(cmd_buf, sizeof(cmd_buf), "a%d %s\r\n", tag, cmd_name);

    result = imap_commandSEND(imap_session_init->ssl, cmd_buf);

    if (strstr(result, "cmd = NULL") != NULL ||
        strstr(result, "SSL_read failed") != NULL) {
        fprintf(stderr, "Failed to send IMAP command: %s\n", cmd_buf);
        free(result);
        return -1;
    }

    /* Verifie que la reponse contient bien "aN OK" pour notre tag,
       pas juste "OK" quelque part dans le texte. */
    snprintf(tag_ok, sizeof(tag_ok), "a%d OK", tag);
    if (strstr(result, tag_ok) == NULL) {
        fprintf(stderr, "IMAP command failed: %s\n", result);
        free(result);
        return -2;
    }

    free(result);
    return 0;
}

