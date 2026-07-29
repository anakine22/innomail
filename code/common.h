#ifndef COMMON_H
#define COMMON_H

#include <openssl/ssl.h>

#define BUF_SIZE 4096

/* Regroupe l'état réseau/TLS partagé par un client IMAP ou SMTP :
   le socket TCP, le contexte OpenSSL et la session TLS. */
typedef struct {
    int      sfd;
    SSL_CTX *ctx;
    SSL     *ssl;
} mail_session;

/*
* Fonction permettant de se connecter à un hôte sur un port donné
* en résolvant le nom d'hôte et en créant un socket TCP.
* INPUTS : const char *host : nom d'hôte ou adresse IP
*          const char *port : numéro de port sous forme de chaîne de caractères
* OUTPUTS : int : descripteur de socket connecté, ou -1 en cas d'erreur
*/
int connect_host(const char *host, const char *port);

/*
* Fonction établissant une connexion TCP puis une session TLS vers un
* hôte/port donnés (IMAPS 993, SMTPS 465, ...). Remplit sess avec le
* socket, le contexte SSL et la session SSL créés.
* INPUTS : mail_session *sess : session à initialiser
*          const char *host : nom d'hôte ou adresse IP
*          const char *port : numéro de port sous forme de chaîne
* OUTPUTS : int : 0 en cas de succès, -1 en cas d'erreur
*/
int mail_connect_tls(mail_session *sess, const char *host, const char *port);

/*
* Fonction fermant proprement une session TLS ouverte par mail_connect_tls
* (arrêt TLS, libération du contexte SSL, fermeture du socket).
* INPUTS : mail_session *sess : session à fermer
* OUTPUTS : aucun (void)
*/
void mail_close(mail_session *sess);

#endif /* COMMON_H */
