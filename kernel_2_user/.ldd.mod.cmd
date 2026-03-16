savedcmd_/home/ubuntu/ldd/kernel_2_user/ldd.mod := printf '%s\n'   ldd.o | awk '!x[$$0]++ { print("/home/ubuntu/ldd/kernel_2_user/"$$0) }' > /home/ubuntu/ldd/kernel_2_user/ldd.mod
