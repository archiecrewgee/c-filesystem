# C-Filesystem

Minimal, hierarchal filesystem using only standard C. Files are stored in exernally managed memory while the structure is tracked on the heap managed internally.

## Quick Start

Docker is required to profile the filesystem functions

 - Build Docker contianer: `make docker-build`
 - Run Docker container: `make docker-activate`
 - Build filesystem profiler: `make build-filesystem`
 - Run filesystem profiler: `make run-filesystem`

## todo
 - build fileystem as lib for release