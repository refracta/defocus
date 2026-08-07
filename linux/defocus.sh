export TCODDIR=$(dirname $0)
export LD_LIBRARY_PATH=../lib/libtcod-1.15.1_build/lib:${LD_LIBRARY_PATH}
export LD_PRELOAD=../lib/mimalloc-2.1.2/out/release/libmimalloc.so
cd ${TCODDIR} && ./defocus_bin $*
