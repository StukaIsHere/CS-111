# Hey! I'm Filing Here

In this lab, I successfully implemented a valid ext2 file system containig a root directory, a lost and found directory, a regular file named hello-world, and a symbolic link named hello that points to hello-world.

## Building

Run the following command to compile the executable:
```shell
make
```
Make sure the run the command in the directory containing all the files. (The directory should contain Makefile.)

## Running

First, run the following executable to create our filesystem.
```shell
./ext2-create
```

The following command dumps the filesystem information for debugging:
```shell
dumpe2fs cs111-base.img
```

The following command checks that the filesystem is correct:
```shell
fsck.ext2 cs111-base.img
```

To mount the file system, we must create a directory, then mount the file system in that directory. The following command does exactly that:
```shell
mkdir mnt
sudo mount -o loop cs111-base.img mnt
```

## Cleaning up

Before cleaning up all file, we must first unmount the file system and delete the directory used for mounting:
```shell
sudo umount mnt
rmdir mnt
```

To clean all other files, run the following command:
```shell
make clean
```
Make sure the run the command in the directory containing all the files. (The directory should contain Makefile.)