# Copies the content of the folder SRC into the folder DST, under a lock.
# Usage: cmake -DSRC=<folder> -DDST=<folder> -P him_copy_assets_locked.cmake
#
# Run by each app's POST_BUILD step (him_assets_desktop.cmake). The apps of a project often share
# their output folder, hence DST: the lock keeps parallel builds from copying the same files at once.
file(MAKE_DIRECTORY "${DST}")
file(LOCK "${DST}.lock" GUARD PROCESS TIMEOUT 600)
file(COPY "${SRC}/" DESTINATION "${DST}")
