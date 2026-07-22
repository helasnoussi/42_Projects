
# DEV_DOC.md

# Inception Developer Documentation

This document explains how developers can set up, build, run, and maintain the Inception project.

---

# Project Overview

The project deploys a WordPress infrastructure using Docker containers.

The stack consists of:

* **NGINX** (reverse proxy and HTTPS termination)
* **WordPress + PHP-FPM**
* **MariaDB**
* **Docker Compose** for orchestration
* **Docker Volumes** for persistent storage

All services are isolated in separate containers and communicate through an internal Docker network.

---

# Environment Setup

## Prerequisites

Before starting, install the following software on the host machine:

### Linux Packages

```bash
sudo apt update
sudo apt install -y \
    docker.io \
    docker-compose-plugin \
    make
```

Verify the installation:

```bash
docker --version
docker compose version
make --version
```

---

## Virtual Machine (Optional)

If using the provided Vagrant environment:

```bash
cd vm
vagrant up
vagrant ssh
```

The project can then be built and executed inside the VM.

---

# Project Structure

```text
.
├── DEV_DOC.md
├── Makefile
├── README.md
├── srcs
│   ├── docker-compose.yml
│   ├── requirements
│   │   ├── mariadb
│   │   │   ├── docker-entrypoint.sh
│   │   │   ├── Dockerfile
│   │   │   ├── init
│   │   │   │   └── WordPress.sql
│   │   │   └── tools
│   │   ├── nginx
│   │   │   ├── certs
│   │   │   │   ├── server.crt
│   │   │   │   └── server.key
│   │   │   ├── conf
│   │   │   │   └── default.conf
│   │   │   ├── docker-entrypoint.sh
│   │   │   └── Dockerfile
│   └── └── wordpress
│           ├── docker-entrypoint.sh
│           └── Dockerfile
│   
├── USER_DOC.md
└── vm
    ├── 2026-06-07-11-26-40.007-VBoxHeadless-251722.log
    ├── 2026-06-07-11-37-44.066-VBoxHeadless-254190.log
    ├── 2026-06-07-11-41-05.033-VBoxHeadless-257261.log
    ├── 2026-06-07-14-23-34.097-VBoxHeadless-259186.log
    ├── provision.sh
    └── Vagrantfile

---

# Configuration Files

## Environment Variables

The project uses an environment file:

```text
srcs/.env
```

Example:

```env
DOMAIN_NAME=localhost

MYSQL_DATABASE=wordpress
MYSQL_USER=wp_user
MYSQL_PASSWORD=wp_password
MYSQL_ROOT_PASSWORD=root_password

WP_ADMIN_USER=admin
WP_ADMIN_PASSWORD=admin_password
WP_ADMIN_EMAIL=admin@example.com

WP_USER=user42
WP_USER_PASSWORD=user_password
WP_USER_EMAIL=user42@example.com
```

These variables are loaded by Docker Compose during deployment.

---

# Secrets Management

Sensitive information should not be hardcoded inside Dockerfiles.

Possible approaches:

### Development Environment

Environment variables stored in:

```text
srcs/.env
```

### Production Environment

Docker Secrets should be used for:

* Database passwords
* Administrator credentials
* TLS private keys

Example secret directory:

```text
secrets/
├── db_password.txt
├── db_root_password.txt
└── wp_admin_password.txt
```

---

# TLS Certificates

Certificates are stored in:

```text
srcs/requirements/nginx/default.conf/
```

Example generation:

```bash
mkdir -p srcs/requirements/nginx/default.conf

openssl req -x509 -nodes -days 365 \
-newkey rsa:2048 \
-keyout srcs/requirements/nginx/default.conf/server.key \
-out srcs/requirements/nginx/default.conf/server.crt \
-subj "/CN=localhost"
```

---

# Building the Project

## Using Makefile

Build all images:

```bash
make
```

or

```bash
make build
```

Equivalent command:

```bash
docker compose -f srcs/docker-compose.yml build
```

---

# Launching the Project

Start the infrastructure:

```bash
make up
```

Equivalent command:

```bash
docker compose -f srcs/docker-compose.yml up -d
```

Verify running containers:

```bash
docker ps
```

---

# Stopping the Project

Stop containers:

```bash
make down
```

Equivalent command:

```bash
docker compose -f srcs/docker-compose.yml down
```

---

# Cleaning the Environment

Remove containers:

```bash
make clean
```

Remove containers, images, networks, and volumes:

```bash
make fclean
```

Equivalent command:

```bash
docker compose down -v --rmi all
```

⚠️ This operation permanently removes stored data.

---

# Container Management

## Display Running Containers

```bash
docker ps
```

---

## Display All Containers

```bash
docker ps -a
```

---

## Inspect a Container

```bash
docker inspect nginx
```

Example:

```bash
docker inspect wordpress
docker inspect mariadb
```

---

## Open a Shell Inside a Container

NGINX:

```bash
docker exec -it nginx sh
```

WordPress:

```bash
docker exec -it wordpress bash
```

MariaDB:

```bash
docker exec -it mariadb bash
```

---
└── docker-entry.sh
# Logs and Debugging

Display all logs:

```bash
docker compose logs
```

Follow logs in real time:

```bash
docker compose logs -f
```
└── docker-entry.sh
Service-specific logs:

```bash
docker logs nginx
docker logs wordpress
docker logs mariadb
```

---

# Volume Management

List volumes:

```bash
docker volume ls
```

Inspect a volume:

```bash
docker volume inspect mariadb_data
```

Remove a volume:

```bash
docker volume rm mariadb_data
```

---

# Data Persistence

The project uses Docker volumes to ensure that data remains available after container recreation.

## MariaDB Data

Stored inside:

```text
/var/lib/mysql
```

Docker volume:

```text
mariadb_data
```

Contains:

* Databases
* Users
* Tables
* WordPress content metadata

---

## WordPress Data

Stored inside:

```text
/var/www/html
```

Docker volume:

```text
wordpress_data
```

Contains:

* WordPress core files
* Plugins
* Themes
* Uploaded media

---

# Verifying Persistence

Create data in WordPress.

Stop and remove containers:

```bash
docker compose down
```

Restart:

```bash
docker compose up -d
```

The website content and database should still be present.

This confirms that Docker volumes are correctly configured.

---

# Useful Commands Summary

| Action            | Command                            |
| ----------------- | ---------------------------------- |
| Build images      | `make build`                       |
| Start stack       | `make up`                          |
| Stop stack        | `make down`                        |
| Remove everything | `make fclean`                      |
| Show containers   | `docker ps`                        |
| Show logs         | `docker compose logs`              |
| Enter container   | `docker exec -it <container> bash` |
| Show volumes      | `docker volume ls`                 |
| Inspect volume    | `docker volume inspect <volume>`   |

---

# Development Workflow

1. Update source code or configuration.
2. Rebuild images:

```bash
make build
```

3. Restart services:

```bash
make down
make up
```

4. Verify logs and container status.
5. Test the application through HTTPS.
