#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 80
#define IP "192.168.1.1"

int main() {
    int sockfd;
    struct sockaddr_in serv_addr;

    // Créer un socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Erreur lors de la création du socket");
        exit(EXIT_FAILURE);
    }

    // Initialiser la structure sockaddr_in
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convertir l'adresse IP en format binaire
    if (inet_pton(AF_INET, IP, &serv_addr.sin_addr) <= 0) {
        perror("Adresse IP invalide");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Tentative de connexion au serveur
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Erreur de connexion");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Connexion réussie au port %d sur %s\n", PORT, IP);
    close(sockfd);

    return 0;
}
