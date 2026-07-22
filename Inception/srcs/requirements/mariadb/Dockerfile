FROM alpine:3.19

RUN apk add --no-cache mariadb mariadb-client

# Désactiver "skip-networking" pour autoriser les connexions TCP/IP depuis le réseau (WordPress)
RUN sed -i "s|skip-networking|# skip-networking|g" /etc/my.cnf.d/mariadb-server.cnf

COPY docker-entrypoint.sh /usr/local/bin/
RUN chmod +x /usr/local/bin/docker-entrypoint.sh

EXPOSE 80 443

ENTRYPOINT ["/usr/local/bin/docker-entrypoint.sh"]