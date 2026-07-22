#!/bin/sh
set -e

echo "[wordpress] starting..."

echo "[wordpress] waiting for mariadb..."

for i in $(seq 1 60); do
    if mysqladmin ping -h mariadb --silent 2>/dev/null; then
        echo "[wordpress] mariadb is ready"
        break
    fi
    sleep 2
done

if ! mysqladmin ping -h mariadb --silent 2>/dev/null; then
    echo "[wordpress] ERROR: mariadb not reachable"
    exit 1
fi

cd /var/www/html

if [ ! -f wp-load.php ]; then
    wp core download --allow-root
fi

if [ ! -f wp-config.php ]; then
    wp config create \
        --dbname="$WORDPRESS_DB_NAME" \
        --dbuser="$WORDPRESS_DB_USER" \
        --dbpass="$WORDPRESS_DB_PASSWORD" \
        --dbhost="mariadb:3306" \
        --allow-root
fi

if ! wp core is-installed --allow-root; then
    wp core install \
        --url="https://${DOMAIN_NAME}" \
        --title="Inception" \
        --admin_user="jehan" \
        --admin_password="$WP_ADMIN_PASSWORD" \
        --admin_email="admin@test.com" \
        --skip-email \
        --allow-root
fi

wp option update home "https://${DOMAIN_NAME}" --allow-root
wp option update siteurl "https://${DOMAIN_NAME}" --allow-root

wp rewrite structure '/%postname%/' --allow-root || true
wp rewrite flush --hard --allow-root || true

echo "[wordpress] ready"

sed -i 's|listen = 127.0.0.1:9000|listen = 0.0.0.0:9000|' /etc/php*/php-fpm.d/www.conf

exec php-fpm82 -F


