#include <stdlib.h>
#include <stdio.h>
#include <netinet/in.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

/* Печать содержимого домашней страницы. В качестве результата передать флаг успешного завершения процесса.*/
void get_home_page (int socket_fd) {
    char buffer[10000];
    ssize_t number_characters_read;

    /* Передать команду HTTP GET для домашней страницы*/
    sprintf (buffer, "GET /\n");
    write (socket_fd, buffer, strlen (buffer));

    /* Читать данные из сокета. Не все данные могут быть возвращены одновременно,продолжать попытку до завершения процесса */
    while (1) {
        number_characters_read = read (socket_fd, buffer, 10000);

        if (number_characters_read == 0) return;

        /* Записать данные в стандартный вывод */
        fwrite (buffer, sizeof (char), number_characters_read, stdout);
    }
}

/////////////////// main
int main (int argc, char* const argv[]) {
    int socket_fd;
    struct sockaddr_in name;
    struct hostent* hostinfo;

    /* Создать сокет */
    socket_fd = socket (PF_INET, SOCK_STREAM, 0);

    /* Сохранить адрес сервера в адрессе сокета */
    name.sin_family = AF_INET; //сокет в домене INET

    /* Преобразовать строку в число */
    hostinfo = gethostbyname (argv[1]);

    if (hostinfo == NULL) return 1;
    else
        name.sin_addr = *((struct in_addr*)hostinfo->h_addr);

    /* Web сервер использует 80 порт */
    name.sin_port = htons (80);

    /* Установить соединение с Web сервером */
    if (connect (socket_fd, (struct sockaddr *)&name, sizeof (struct sockaddr_in)) == -1) {
        perror ("connect");
        return 1;
    }

    /* Получить домашнюю страницу */
    get_home_page (socket_fd);

    return 0;
}
