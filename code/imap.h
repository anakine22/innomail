#ifndef IMAP_H
#define IMAP_H

#include <stddef.h>

#include <openssl/ssl.h>

/* Commandes IMAP (RFC 3501), regroupées par état de connexion. */
typedef enum {
    /* Any State */
    IMAP_CMD_CAPABILITY,
    IMAP_CMD_NOOP,
    IMAP_CMD_LOGOUT,

    /* Not Authenticated State */
    IMAP_CMD_STARTTLS,
    IMAP_CMD_AUTHENTICATE,
    IMAP_CMD_LOGIN,

    /* Authenticated State */
    IMAP_CMD_SELECT,
    IMAP_CMD_EXAMINE,
    IMAP_CMD_CREATE,
    IMAP_CMD_DELETE,
    IMAP_CMD_RENAME,
    IMAP_CMD_SUBSCRIBE,
    IMAP_CMD_UNSUBSCRIBE,
    IMAP_CMD_LIST,
    IMAP_CMD_LSUB,
    IMAP_CMD_STATUS,
    IMAP_CMD_APPEND,

    /* Selected State */
    IMAP_CMD_CHECK,
    IMAP_CMD_CLOSE,
    IMAP_CMD_UNSELECT,
    IMAP_CMD_EXPUNGE,
    IMAP_CMD_SEARCH,
    IMAP_CMD_FETCH,
    IMAP_CMD_STORE,
    IMAP_CMD_COPY,
    IMAP_CMD_UID,

    /* Extensions courantes */
    IMAP_CMD_IDLE,
    IMAP_CMD_MOVE,
} imap_cmd_type;

static const char *CMD_Linker[28] = {
    "CAPABILITY",
    "NOOP",
    "LOGOUT",
    "STARTTLS",
    "AUTHENTICATE",
    "LOGIN",
    "SELECT",
    "EXAMINE",
    "CREATE",
    "DELETE",
    "RENAME",
    "SUBSCRIBE",
    "UNSUBSCRIBE",
    "LIST",
    "LSUB",
    "STATUS",
    "APPEND",
    "CHECK",
    "CLOSE",
    "UNSELECT",
    "EXPUNGE",
    "SEARCH",
    "FETCH",
    "STORE",
    "COPY",
    "UID",
    "IDLE",
    "MOVE"
};
/* Etat d'une session IMAP : la connexion TLS (partagée via common.h) et
   le compteur de tags ("a1", "a2", ...) pour les prochaines commandes.
   Pas encore utilisé par imap_command (cf. discussion sur imap_send). */
typedef struct {
    SSL *ssl;
    int  tag_counter;
} imap_session;

/*
* Fonction transformant une chaîne en chaîne IMAP entre guillemets,
* en échappant '\' et '"', afin que les identifiants/mots de passe
* contenant des caractères spéciaux IMAP (ex: ")", "[", "*") ne soient
* pas interprétés comme de la syntaxe de commande.
* INPUTS : char *out : buffer de sortie qui recevra la chaîne quotée
*          size_t out_size : taille totale du buffer out
*          const char *in : chaîne source à quoter
* OUTPUTS : aucun (void), le résultat est écrit dans out (terminé par '\0')
*/
void imap_quote(char *out, size_t out_size, const char *in);

/*
* Fonction envoyant une commande IMAP (si fournie) puis lisant la
* réponse du serveur sur la session TLS, en la ré-assemblant tant
* qu'aucune fin de ligne ("\r\n") n'a été reçue, avant de l'afficher.
* INPUTS : SSL *ssl : session TLS établie (via mail_connect_tls) sur
*                     laquelle envoyer/recevoir
*          const char *cmd : commande IMAP à envoyer (avec "\r\n" final),
*                             ou NULL pour uniquement lire une réponse
*                             (ex: le message de bienvenue du serveur)
* OUTPUTS : int : 0 en cas de succès, -1 en cas d'erreur d'écriture ou
*                 de lecture sur la session TLS
*/
char *imap_commandSEND(SSL *ssl, const char *cmd);

int imap_command(imap_session *imap_session_init, imap_cmd_type cmd_type);

#endif /* IMAP_H */
