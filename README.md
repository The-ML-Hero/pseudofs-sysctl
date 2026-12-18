# sysctlfs

A pseudofs(9) filesystem for FreeBSD that mirrors the sysctl(9) tree as
directories and, eventually, files.

The goal is to make kernel state browsable with ordinary tools such as `ls`,
`cd` and `cat`. This is a prototype for the FreeBSD GSoC idea "sysctlfs"
(mentor listed: Jake Freeland).

## Status

Experimental. The sysctl node tree shows up as directories, but there are no
files yet, so you can't read or write values.

## Build and test

Tested on FreeBSD 15.1-RELEASE (amd64) with VirtualBox. Build against a
source tree that matches the running kernel, and run the commands after
`make` as root.

```sh
make
kldload ./sysctlfs.ko
mount -t sysctlfs sysctlfs /mnt
ls /mnt/vfs/cache
umount /mnt && kldunload sysctlfs
```

## How it works

When the module loads, its init function takes `sysctl_wlock()` and walks
`sysctl__children` with `SYSCTL_FOREACH`. It creates a pseudofs directory for
each `CTLTYPE_NODE` and recurses into `SYSCTL_CHILDREN()`. The top level `sysctl` node is skipped. 
If any directory can't be created, the walk stops, the lock is released and the module fails to load.

## Known limitations

- Leaves are not shown yet, so a directory that contains only leaves looks
  empty.
- The tree is built once, at load. Sysctls added later don't appear, and
  directories for nodes removed later stay until the module is unloaded.
- The global sysctl write lock is held while the tree is built, which blocks
  other sysctl lookups for that time.

## Open design questions

- **Locking.** `SYSCTL_RLOCK` is private to `kern_sysctl.c`, so a module can
  only take the write lock. Should the kernel export a read lock or an
  iterator?
- **Build at load or resolve on demand.** A prebuilt tree is simple and fits
  pseudofs, but goes stale. Resolving each lookup against the live tree stays
  current, but pseudofs is designed around nodes created in advance.
  
## License

BSD-2-Clause
