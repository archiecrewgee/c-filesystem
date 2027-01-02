# environment
docker-build:
	docker build . -t filesystem

docker-activate:
	docker run -ti -v .:/code filesystem

# build
build-profile:
	cmake --preset filesystem-profile && cmake --build --preset filesystem-profile --clean-first

build-example:
	cmake --preset filesystem-example && cmake --build --preset filesystem-example --clean-first

# run
run-profile:
	build/filesystem-profile/bin/filesystem-profile

run-example:
	build/filesystem-example/bin/filesystem-example

# analyse
analyse-filesystem:
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes build/filesystem/bin/filesystem 