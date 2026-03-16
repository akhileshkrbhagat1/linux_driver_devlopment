savedcmd_/home/ubuntu/ldd/loadable_module/ldd.mod := printf '%s\n'   ldd.o | awk '!x[$$0]++ { print("/home/ubuntu/ldd/loadable_module/"$$0) }' > /home/ubuntu/ldd/loadable_module/ldd.mod
