#include <sys/param.h>
#include <sys/systm.h>
#include <sys/kernel.h>
#include <sys/lock.h>
#include <sys/malloc.h>
#include <sys/module.h>
#include <sys/mount.h>
#include <sys/mutex.h>
#include <sys/proc.h>
#include <sys/sbuf.h>
#include <sys/sysctl.h>
#include <sys/vnode.h>

#include <fs/pseudofs/pseudofs.h>

static int
sysctlfs_init(PFS_INIT_ARGS)
{
	struct sysctl_oid *oidp;
	struct pfs_node *dir;
	int error;

	sysctl_wlock();
	error = 0;
	SYSCTL_FOREACH(oidp, &sysctl__children) {
		if ((oidp->oid_kind & CTLTYPE) != CTLTYPE_NODE)
			continue;
		error = pfs_create_dir(pi->pi_root, &dir, oidp->oid_name,
		    NULL, NULL, NULL, 0);
		if ( error != 0 ) {
			break;
		}
	}
	sysctl_wunlock();
	return (error);
}

static int
sysctlfs_uninit(PFS_INIT_ARGS)
{
	return (0);
}

PSEUDOFS(sysctlfs, 1, 0);
