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
sysctlfs_build(struct sysctl_oid_list *list, struct pfs_node *parent)
{
	struct sysctl_oid *oidp;
	struct pfs_node *dir;
	int error;

	error = 0;
	SYSCTL_FOREACH(oidp, list) {
		if ((oidp->oid_kind & CTLTYPE) != CTLTYPE_NODE)
			continue;
		if (list == &sysctl__children && oidp->oid_number == CTL_SYSCTL)
			continue;

		error = pfs_create_dir(parent, &dir, oidp->oid_name,
		    NULL, NULL, NULL, 0);
		if (error != 0)
			return (error);

		error = sysctlfs_build(SYSCTL_CHILDREN(oidp), dir);
		if (error != 0)
			return (error);
	}
	return (error);
}

static int
sysctlfs_init(PFS_INIT_ARGS)
{
	int error;

	sysctl_wlock();
	error = sysctlfs_build(&sysctl__children, pi->pi_root);
	sysctl_wunlock();

	return (error);
}
static int
sysctlfs_uninit(PFS_INIT_ARGS)
{
	return (0);
}

PSEUDOFS(sysctlfs, 1, 0);
