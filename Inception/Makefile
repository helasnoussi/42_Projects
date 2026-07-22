NAME = inception
COMPOSE = docker compose
FILE = srcs/docker-compose.yml

# =========================
# 		CORE
# =========================

all: up

build:
	$(COMPOSE) -f $(FILE) build

up:
	$(COMPOSE) -f $(FILE) up -d --build

down:
	$(COMPOSE) -f $(FILE) down --remove-orphans

stop:
	$(COMPOSE) -f $(FILE) stop

restart: down up

# =========================
# 		CLEAN
# =========================

clean: down
	docker rm -f $$(docker ps -aq) 2>/dev/null || true

fclean: clean
	docker rmi -f $$(docker images -q) 2>/dev/null || true
	docker volume prune -f || true

# =========================
# 		DEBUG
# =========================

ps:
	$(COMPOSE) -f $(FILE) ps

logs:
	$(COMPOSE) -f $(FILE) logs -f

shell-nginx:
	docker exec -it nginx sh

shell-wordpress:
	docker exec -it wordpress sh

shell-mariadb:
	docker exec -it mariadb sh

# =========================
# 		REBUILD
# =========================

re: fclean all

.PHONY: all build up down stop clean fclean re ps logs restart shell-nginx shell-wordpress shell-mariadb