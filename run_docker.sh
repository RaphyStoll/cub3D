#!/bin/bash

IMAGE_NAME="cub3d-linux"
CONTAINER_NAME="cub3d_container"

case "$1" in
build)
	echo "🟦 Démarrage de colima ..."
	colima start
	echo "🔨 Building Docker image '$IMAGE_NAME'..."
	make fclean
	colima start
	docker buildx create --name cub3d_builder 2>/dev/null || docker buildx use cub3d_builder
	docker buildx build --load -t "$IMAGE_NAME" .
	;;
run)
	
	echo "🟦 Démarrage de XQuartz ..."
	open -a XQuartz
	sleep 2
	xhost +localhost
	echo "🟦 Démarrage de colima ..."
	colima start
	echo "🚀 Running container from image '$IMAGE_NAME'..."
	docker run -it --rm --name "$CONTAINER_NAME" -v "$(pwd)":/app "$IMAGE_NAME"
	;;
exec)
	shift
	echo "▶️ Running command in container: $@"
	colima start
	docker run -it --rm --name "$CONTAINER_NAME" -v "$(pwd)":/app "$IMAGE_NAME" "$@"
	;;
help | *)
	echo "Usage: $0 [build|run|exec <command>]"
	echo "  build         Build the Docker image"
	echo "  run           Run container interactively"
	echo "  exec <cmd>    Run a command inside the container (non-interactive)"
	;;
esac
