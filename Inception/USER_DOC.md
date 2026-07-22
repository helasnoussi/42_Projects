
# USER_DOC.md

# Inception User Documentation

This document explains how to use and manage the Inception infrastructure.

---

# Overview

The Inception stack provides a complete WordPress website running inside Docker containers.

The stack includes the following services:

| Service             | Purpose                                                 |
| ------------------- | ------------------------------------------------------- |
| NGINX               | Web server and reverse proxy handling HTTPS connections |
| WordPress (PHP-FPM) | Website application and content management system       |
| MariaDB             | Database used by WordPress                              |

All services run inside Docker containers and communicate through an internal Docker network.

---

# Starting the Project

Navigate to the project directory:

```bash
cd srcs
```

Build and start all services:

```bash
docker compose up -d --build
```

Expected output:

```bash
[+] Running 3/3
 ✔ mariadb
 ✔ wordpress
 ✔ nginx
```

Verify that the containers are running:

```bash
docker ps
```

You should see three running containers:

* nginx
* wordpress
* mariadb

---

# Stopping the Project

Stop all services:

```bash
docker compose down
```

Stop services and remove associated volumes:

```bash
docker compose down -v
```

⚠️ Warning: Removing volumes will permanently delete the database and WordPress data.

---

# Accessing the Website

Once the containers are running, open a web browser and navigate to:

```text
https://localhost
```

or

```text
https://<server-ip>
```

Depending on your environment.

Because the project uses HTTPS, the browser may display a security warning if self-signed certificates are used.

Proceed to the website and complete the WordPress installation if it has not already been configured.

---

# Accessing the WordPress Administration Panel

The WordPress administration interface is available at:

```text
https://localhost/wp-admin
```

or

```text
https://<server-ip>/wp-admin
```

Log in using the administrator account created during the WordPress setup process.

---

# Credentials Management

## Database Credentials

Database credentials are defined in the environment configuration files used by Docker Compose.

Typical variables include:

```env
MYSQL_DATABASE=wordpress
MYSQL_USER=wp_user
MYSQL_PASSWORD=********
MYSQL_ROOT_PASSWORD=********
```

These values are loaded into the containers when the stack starts.

## WordPress Administrator Credentials

The WordPress administrator account is created during initialization.

Typical variables:

```env
WP_ADMIN_USER=admin
WP_ADMIN_PASSWORD=********
WP_ADMIN_EMAIL=admin@example.com
```

Store these credentials securely.

Do not commit passwords or secret configuration files to version control.

---

# Checking Service Health

## Verify Running Containers

```bash
docker ps
```

Expected result:

```bash
CONTAINER ID   IMAGE
xxxx           nginx
xxxx           wordpress
xxxx           mariadb
```

---

## Check Container Logs

NGINX logs:

```bash
docker logs nginx
```

WordPress logs:

```bash
docker logs wordpress
```

MariaDB logs:

```bash
docker logs mariadb
```

---

## Check HTTPS Availability

Verify that NGINX is listening on port 443:

```bash
ss -lntp | grep 443
```

Expected output:

```bash
LISTEN 0 511 *:443
```

---

## Verify TLS Configuration

Test TLS 1.2:

```bash
openssl s_client -connect localhost:443 -tls1_2
```

Test TLS 1.3:

```bash
openssl s_client -connect localhost:443 -tls1_3
```

Both commands should complete successfully.

---

## Verify Database Connectivity

Access the MariaDB container:

```bash
docker exec -it mariadb bash
```

Connect to MariaDB:

```bash
mysql -u root -p
```

List databases:

```sql
SHOW DATABASES;
```

The WordPress database should appear in the list.

---

# Data Persistence

The project uses Docker volumes to persist data.

Stored data includes:

* WordPress files
* WordPress uploads
* MariaDB database files

Volumes remain available even if containers are recreated.

To display existing volumes:

```bash
docker volume ls
```

---

# Troubleshooting

## Website Not Accessible

Verify that:

```bash
docker ps
```

shows all containers running.

Check NGINX logs:

```bash
docker logs nginx
```

---

## WordPress Cannot Connect to Database

Verify:

```bash
docker logs mariadb
docker logs wordpress
```

Check that the database credentials in the environment configuration match those used by WordPress.

---

## Container Restart Loop

Inspect logs:

```bash
docker compose logs
```

This command displays startup errors and configuration issues for all services.

---

# Maintenance

Rebuild containers after configuration changes:

```bash
docker compose up -d --build
```

Update containers:

```bash
docker compose pull
docker compose up -d
```

Backup persistent data regularly to avoid data loss.
