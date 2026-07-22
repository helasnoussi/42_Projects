FROM alpine:3.19

# =====================================================
# INSTALL PACKAGES
# =====================================================
RUN apk add --no-cache \
    php82 \
    php82-fpm \
    php82-mysqli \
    php82-phar \
    php82-mbstring \
    php82-openssl \
    php82-curl \
    php82-json \
    php82-xml \
    php82-zip \
    php82-dom \
    php82-session \
    php82-tokenizer \
    php82-simplexml \
    mariadb-client \
    curl \
    wget \
    unzip \
    netcat-openbsd

# =====================================================
# PHP CONFIG (safe for Alpine versions)
# =====================================================
RUN sed -i 's|memory_limit = .*|memory_limit = 512M|' /etc/php*/php.ini

# =====================================================
# PHP-FPM: allow external connections (IMPORTANT)
# =====================================================
RUN sed -i 's|listen = 127.0.0.1:9000|listen = 0.0.0.0:9000|' \
    /etc/php*/php-fpm.d/www.conf

# =====================================================
# WP-CLI
# =====================================================
RUN curl -o /usr/local/bin/wp \
    https://raw.githubusercontent.com/wp-cli/builds/gh-pages/phar/wp-cli.phar \
    && chmod +x /usr/local/bin/wp

# =====================================================
# RUNTIME DIR
# =====================================================
RUN mkdir -p /run/php /var/www/html

# =====================================================
# ENTRYPOINT
# =====================================================
COPY docker-entrypoint.sh /usr/local/bin/docker-entrypoint.sh
RUN chmod +x /usr/local/bin/docker-entrypoint.sh

# =====================================================
# WORKDIR
# =====================================================
WORKDIR /var/www/html

EXPOSE 9000

ENTRYPOINT ["/usr/local/bin/docker-entrypoint.sh"]
