#!/bin/sh
set -e

echo "[mariadb] starting..."

mkdir -p /var/lib/mysql
mkdir -p /run/mysqld
chown -R mysql:mysql /var/lib/mysql /run/mysqld

# init DB
if [ ! -d "/var/lib/mysql/mysql" ]; then
    mariadb-install-db --user=mysql --datadir=/var/lib/mysql
fi

# start DB
mysqld --user=mysql --datadir=/var/lib/mysql --bind-address=0.0.0.0 &
PID=$!

# wait MariaDB REALLY ready
for i in $(seq 1 30); do
    mysqladmin ping -u root --silent && break
    echo "[mariadb] waiting..."
    sleep 15
done

# create DB
mysql -u root << EOF
CREATE DATABASE IF NOT EXISTS ${MYSQL_DATABASE};
CREATE USER IF NOT EXISTS '${MYSQL_USER}'@'%' IDENTIFIED BY '${MYSQL_PASSWORD}';
GRANT ALL PRIVILEGES ON ${MYSQL_DATABASE}.* TO '${MYSQL_USER}'@'%';
FLUSH PRIVILEGES;
EOF

echo "[mariadb] ready"

wait $PID
