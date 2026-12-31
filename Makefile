# environment
docker-build:
	docker build . -t filesystem

docker-activate:
	docker run -ti -v .:/code filesystem

# build
build-filesystem:
	cmake --preset filesystem && cmake --build --preset filesystem --clean-first

# run
run-filesystem:
	build/filesystem/bin/filesystem

# analyse
analyse-filesystem:
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes build/filesystem/bin/filesystem 