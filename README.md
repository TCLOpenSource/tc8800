# tc8800

# 0. download an generic arm architecture toolchains

# 1. build kernel

## cd kernel path
cd kernel

## generate configs
cp arch/arm64/configs/gki_defconfig .config

make ARCH=arm64 CHIP_NAME=${CHIP_NAME} LLVM=1 CROSS_COMPILE=${CROSS_COMPILE} olddefconfig

## compile with prebuilts toolchains
make -jN ARCH=arm64 CHIP_NAME=${CHIP_NAME} LLVM=1 CROSS_COMPILE=${CROSS_COMPILE} vmlinux

