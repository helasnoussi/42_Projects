# Inception

*This project has been created as part of the 42 curriculum by <helsnous>.*

---

# Description

Inception is a system administration and containerization project that aims to deploy a complete web infrastructure using Docker. The project focuses on building isolated services, configuring secure communication between them, and ensuring data persistence through Docker volumes.

The infrastructure is composed of three containers:

* **NGINX**: acts as a reverse proxy and web server, configured to accept only TLS v1.2 and TLS v1.3 connections.
* **WordPress + PHP-FPM**: provides the web application layer and handles PHP execution.
* **MariaDB**: stores WordPress data in a dedicated database service.

All services are deployed using **Docker Compose**, allowing reproducible and automated deployment while maintaining clear separation of responsibilities between containers.

## Sources Used

The project relies on the following technologies and official sources:

* Docker Engine and Docker Compose
* Debian `oldstable-slim` base images
* NGINX official documentation
* WordPress official documentation
* PHP-FPM official documentation
* MariaDB official documentation
* OpenSSL documentation for TLS certificate generation

## Main Design Choices

### Debian as Base Image

The project uses **Debian oldstable-slim** as the base operating system for custom images.

Reasons for this choice:

* Excellent compatibility with PHP and WordPress dependencies.
* Stable glibc environment.
* Reliable package management.
* Easier installation of PHP extensions compared to Alpine Linux.
* Good balance between stability, security, and image size.

### Service Separation

Each service runs in its own container:

* NGINX handles incoming HTTPS requests.
* WordPress processes PHP requests through PHP-FPM.
* MariaDB manages database operations.

This architecture follows the Unix philosophy of one responsibility per service and improves maintainability, scalability, and security.

### Persistent Storage

Docker volumes are used to persist:

* WordPress website files.
* MariaDB database files.

This ensures that data survives container recreation and image updates.

### Secure Communication

The web server is configured with:

* HTTPS only.
* TLS v1.2 and TLS v1.3 support.
* Internal Docker networking for inter-container communication.
* No direct exposure of the database service to the public network.

---

# Technical Comparisons

## Virtual Machines vs Docker

| Virtual Machines                       | Docker Containers                               |
| -------------------------------------- | ----------------------------------------------- |
| Virtualize an entire operating system. | Virtualize applications and their dependencies. |
| Require a guest OS for each instance.  | Share the host kernel.                          |
| Higher resource consumption.           | Lightweight and efficient.                      |
| Slower startup times.                  | Start almost instantly.                         |
| Strong isolation at OS level.          | Process-level isolation.                        |

### Choice

Docker was chosen because it provides lightweight, reproducible environments while consuming significantly fewer resources than virtual machines. However, a virtual machine is still used as the deployment environment to comply with the project's infrastructure requirements and to isolate Docker from the host system.

---

## Secrets vs Environment Variables

| Docker Secrets                                | Environment Variables                                       |
| --------------------------------------------- | ----------------------------------------------------------- |
| Designed for sensitive data.                  | Intended for general configuration.                         |
| Stored separately from container definitions. | Visible in container configuration and process environment. |
| Better security model.                        | Easier to use but less secure.                              |
| Accessed as files inside containers.          | Accessed directly through environment variables.            |

### Choice

Environment variables are sufficient for local development and educational purposes. For production environments, Docker Secrets should be preferred for storing sensitive information such as database passwords, API keys, and certificates.

---

## Docker Network vs Host Network

| Docker Bridge Network                                       | Host Network                             |
| ----------------------------------------------------------- | ---------------------------------------- |
| Containers communicate through an isolated virtual network. | Containers share the host network stack. |
| Better isolation.                                           | Reduced isolation.                       |
| Internal DNS resolution between containers.                 | No container-specific network namespace. |
| Safer by default.                                           | Higher exposure to security risks.       |

### Choice

A Docker bridge network was chosen because it provides service isolation, internal name resolution (`wordpress`, `mariadb`, `nginx`), and better security while keeping services separated from the host network.

---

## Docker Volumes vs Bind Mounts

| Docker Volumes                                                   | Bind Mounts                                     |
| ---------------------------------------------------------------- | ----------------------------------------------- |
| Managed directly by Docker.                                      | Direct mapping to a host directory.             |
| Portable across environments.                                    | Host-dependent paths.                           |
| Better integration with Docker backups and lifecycle management. | Easier access from the host filesystem.         |
| Recommended for persistent application data.                     | Useful for development and configuration files. |

### Choice

Docker volumes are used for WordPress and MariaDB data because they provide persistence, portability, and easier management. Bind mounts are mainly useful during development when direct access to files from the host system is required.

---

# Instructions

## Prerequisites

The host machine must have:

* VirtualBox (or another supported virtualization solution)
* Vagrant
* Docker
* Docker Compose

The host operating system can be Fedora, Ubuntu, or any Linux distribution compatible with the required tools.

---

## 1. Create the Virtual Machine

Navigate to the VM directory and start the virtual machine:

```bash
cd /home/helsnous/Documents/Inception/vm
vagrant up
vagrant ssh
```

---

## 2. Provision the VM

Install Docker and Docker Compose inside the virtual machine.

Verify the installation:

```bash
docker --version
docker compose version
```

---

## 3. Copy the Project into the VM

If a shared folder is not already configured through Vagrant:

```bash
scp -r ./ /home/vagrant/inception
```

Alternatively, clone the repository directly inside the VM:

```bash
git clone <repository-url> inception
cd inception
```

---

## 4. Generate TLS Certificates

### Option A — Let's Encrypt (Production)

Use Certbot and ensure the domain points to the virtual machine.

### Option B — Self-Signed Certificates (Testing)

```bash
mkdir -p srcs/requirements/nginx/certs

openssl req -x509 -nodes -days 365 -newkey rsa:2048 \
  -keyout srcs/requirements/nginx/certs/server.key \
  -out srcs/requirements/nginx/certs/server.crt \
  -subj "/CN=example.local"
```

Ensure that the generated certificates are readable by the NGINX container.

---

## 5. Configure MariaDB

MariaDB is responsible for storing WordPress data.

Create an initialization script such as:

`srcs/requirements/mariadb/init/wordpress.sql`

```sql
CREATE DATABASE IF NOT EXISTS wordpress;

CREATE USER IF NOT EXISTS 'wp_user'@'%'
IDENTIFIED BY 'wp_pass';

GRANT ALL PRIVILEGES ON wordpress.* TO 'wp_user'@'%';

FLUSH PRIVILEGES;
```

A persistent volume should be mounted to:

```text
/var/lib/mysql
```

---

## 6. Configure WordPress and PHP-FPM

Recommended base image:

```dockerfile
FROM debian:oldstable-slim
```

Install PHP-FPM and the required extensions:

* mysqli
* pdo_mysql
* gd
* zip
* intl
* exif

Example:

```dockerfile
FROM php:8.1-fpm

RUN apt-get update && apt-get install -y \
    libpng-dev \
    libjpeg-dev \
    libzip-dev \
    libonig-dev \
 && docker-php-ext-install \
    pdo_mysql \
    mysqli \
    gd \
    zip \
    exif

WORKDIR /var/www/html
```

PHP-FPM should listen on port:

```text
9000
```

---

## 7. Configure NGINX

NGINX must:

* Listen on port 443.
* Use the generated TLS certificates.
* Allow only TLS v1.2 and TLS v1.3.
* Forward PHP requests to the WordPress container.

Example SSL configuration:

```nginx
ssl_protocols TLSv1.2 TLSv1.3;
```

---

## 8. Configure Docker Compose

Create the deployment configuration:

```text
srcs/docker-compose.yml
```

The compose file should define:

* nginx
* wordpress
* mariadb

as well as their corresponding networks and persistent volumes.

---

## 9. Build and Start the Infrastructure

From the directory containing `docker-compose.yml`:

```bash
docker compose build
docker compose up -d
```

Check running containers:

```bash
docker ps
```

---

## 10. Verification

Verify that NGINX is listening on port 443:

```bash
ss -lntp | grep 443
```

Test TLS support:

```bash
openssl s_client -connect 127.0.0.1:443 -tls1_2
```

```bash
openssl s_client -connect 127.0.0.1:443 -tls1_3
```

Access WordPress:

```text
https://<VM_IP>
```

or

```text
https://localhost:8443
```

if port forwarding is configured.

---

## 11. Security and Backups

Recommendations:

* Do not expose MariaDB outside the internal Docker network.
* Use persistent Docker volumes for database and website data.
* Regularly back up:

  * MariaDB data
  * WordPress content
  * TLS certificates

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

```

---

# Resources

## Official Documentation

* Docker Documentation: https://docs.docker.com/
* Docker Compose Documentation: https://docs.docker.com/compose/
* NGINX Documentation: https://nginx.org/en/docs/
* WordPress Documentation: https://wordpress.org/documentation/
* PHP-FPM Documentation: https://www.php.net/manual/en/install.fpm.php
* MariaDB Documentation: https://mariadb.com/kb/en/documentation/
* OpenSSL Documentation: https://www.openssl.org/docs/

## Recommended Articles and Tutorials

* Docker Best Practices Guide
* NGINX SSL/TLS Configuration Guide
* WordPress Docker Deployment Documentation
* MariaDB Security Best Practices

## AI Usage Disclosure

Artificial Intelligence tools (ChatGPT) were used during the development of this project for:

* Reviewing infrastructure architecture decisions.
* Improving technical documentation and README formatting.
* Verifying Docker, NGINX, WordPress, and MariaDB configuration examples.
* Assisting with troubleshooting and debugging configuration issues.

All implementation decisions, container configuration, infrastructure setup, testing, and validation were performed manually by the project author.

