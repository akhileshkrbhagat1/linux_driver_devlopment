def main():
    driver_handle = open('/proc/Kr_driver')
    messagge_from_kernel = driver_handle.readline()
    print(messagge_from_kernel)
    driver_handle.close()
    return

main()