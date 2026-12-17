/* SPDX-License-Identifier: LGPL-2.1-or-later */

#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <signal.h>
#include <locale.h>
#include <dlfcn.h>
#ifdef __FreeBSD__
#include <pthread_np.h>
#include <sys/cpuset.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>
#include <netdb.h>
/* DIOCGSECTORSIZE ioctl from <sys/disk.h> — we define it manually to avoid
 * pulling in <sys/conf.h> which conflicts with our compat <sys/queue.h>. */
#ifndef DIOCGSECTORSIZE
#define DIOCGSECTORSIZE _IOR('d', 128, u_int)
#endif
#endif
#ifdef __FreeBSD__
#include <sys/event.h>
#include <sys/pidfd.h>
#endif
#include <sys/stat.h>
#include <sys/socket.h>
#include <sys/mount.h>
#include <malloc.h>
#include <sys/personality.h>
#include <sys/prctl.h>
#include <sys/pidfd.h>
#include <sys/kcmp.h>
#include <shadow.h>
#include <gshadow.h>
#include <linux/openat2.h>
#include <linux/fs.h>
#include <sched.h>
#include <spawn.h>
#include <dirent.h>
#include <pwd.h>
#include <shadow.h>
#include <stdbool.h>
#include <mqueue.h>
#include <sys/resource.h>
#include <sys/vfs.h>
#include <sys/auxv.h>
#include <grp.h>
#include <gshadow.h>
#include <pthread.h>
#include <linux/if_arp.h>

/* Forward declarations for stub functions whose system headers don't exist on FreeBSD */
unsigned int parse_printf_format(const char *fmt, size_t n, int *types);
const char *capability_to_name(int cap);
struct sd_netlink;
typedef int ResolveInterfaceNameFlag;
int rtnl_resolve_ifname_full(struct sd_netlink **rtnl, ResolveInterfaceNameFlag flags, const char *name, char **ret_name, char ***ret_altnames);
struct hw_addr_data;
int rtnl_get_link_info_full(struct sd_netlink **rtnl, int ifindex, char **ret_name, char ***ret_altnames, unsigned short *ret_iftype, unsigned *ret_flags, char **ret_kind, struct hw_addr_data *ret_hw_addr, struct hw_addr_data *ret_permanent_hw_addr);
int copy_tree_at_full(int fdf, const char *from, int fdt, const char *to, uid_t override_uid, gid_t override_gid, unsigned int copy_flags, uint64_t ts_clamp, void *denylist, void *subvolumes, void *progress_path, void *progress_bytes, void *userdata);
int copy_times_full(int fdf, int fdt, unsigned int flags, uint64_t ts_clamp);
int image_path_lock(int scope, const char *path, int operation, void *global, void *local);
int sd_netlink_open(void **ret);
int sd_netlink_call(void *rtnl, void *m, uint64_t timeout, void **ret_reply);
int sd_netlink_message_get_errno(void *m);
int sd_netlink_message_get_type(void *m, uint16_t *type);
void *sd_netlink_message_next(void *m);
int sd_netlink_message_read_u32(void *m, unsigned short attr, uint32_t *ret);
int sd_netlink_message_read_data(void *m, unsigned short attr, size_t *ret_size, void **ret_data);
int sd_netlink_message_append_s32(void *m, unsigned short attr, int32_t val);
void *sd_netlink_message_unref(void *m);
void *sd_netlink_unref(void *rtnl);
int sd_rtnl_message_new_nsid(void *rtnl, void **ret, uint16_t type, int ifindex);
int sd_sock_diag_socket_open(void);
int sd_sock_diag_message_new_unix(void *sock_diag, void **ret, int family);

/* Capability utility stubs */
unsigned long capability_from_name(const char *name);
int capability_set_to_string(const void *c, char **ret);
int capability_set_to_string_negative(const void *c, char **ret);

/* Additional stub forward declarations */
int sd_netlink_message_open_container(void *m, uint16_t attr_type);
int sd_netlink_message_close_container(void *m);
int sd_netlink_message_append_data(void *m, uint16_t attr_type, const void *data, size_t len);
const char *arphrd_to_name(int id);
int arphrd_to_hw_addr_len(int id);
int copy_bytes_full(int fdf, int fdt, uint64_t max_bytes, unsigned int copy_flags,
                    void **ret_remains, size_t *ret_remains_size,
                    void *progress, void *userdata);
void *dissected_image_unref(void *m);
int dissect_image_file_and_warn(const char *path, const void *verity, const void *mount_options,
                                const void *image_policy, const void *image_filter,
                                unsigned int flags, void **ret);
int dissect_loop_device_and_warn(void *loop, const void *verity, const void *mount_options,
                                 const void *image_policy, const void *image_filter,
                                 unsigned int flags, void **ret);
int dissected_image_decrypt(void *m, const char *root, const char *passphrase,
                            const void *verity, const void *image_policy,
                            unsigned int flags);
int dissected_image_mount(void *m, const char *where, uid_t uid_shift, uid_t uid_range,
                          int userns_fd, unsigned int flags);
int dissected_image_guess_verity_roothash(void *m, void *verity);
int dissected_image_load_verity_sig_partition(void *m, int fd, void *verity);
int dissected_image_relinquish(void *m);
bool dm_verity_require_signatures(void);
int mount_image_privately_full(const char *image, const void *image_policy,
                               unsigned int flags, const char *passphrase,
                               unsigned int ask_password_flags,
                               char **ret_directory,
                               int *ret_dir_fd, void **ret_loop_device);
void verity_settings_done(void *verity);
int verity_settings_copy(void *dest, const void *source);
int mkdir_foreign_at_full(int parent_fd, const char *name, unsigned int mode,
                          unsigned int xopen_flags, int *ret_directory_fd);
int mountfsd_connect(void **ret);
int mountfsd_mount_image_fd(void *vl, int image_fd, int userns_fd,
                            const void *options, const void *image_policy,
                            const void *verity, unsigned int flags, void **ret);
int mountfsd_mount_image_fd_full(void *vl, int image_fd, int userns_fd,
                                 const void *options, const void *image_policy,
                                 const void *verity, unsigned int flags,
                                 int pin_image_policy, void **ret,
                                 void **ret_pinned_image_policy);
int mountfsd_mount_directory_fd(void *vl, int directory_fd, int userns_fd,
                                unsigned int flags, int *ret_mount_fd);
const char *nl80211_iftype_to_string(int i);
int quotactl_fd(int fd, int cmd, int id, void *addr);
int get_mempolicy(int *mode, unsigned long *nodemask, unsigned long maxnode,
                  void *addr, unsigned long flags);
int set_mempolicy(int mode, const unsigned long *nodemask, unsigned long maxnode);
int sd_netlink_message_append_u32(void *m, unsigned short attr, uint32_t val);
int sd_netlink_message_append_in_addr(void *m, unsigned short attr, const void *in);
int sd_netlink_message_append_in6_addr(void *m, unsigned short attr, const void *in6);
int sd_netlink_message_read_in_addr(void *m, unsigned short attr, void *ret);
int sd_netlink_message_set_request_dump(void *m, int dump);
int local_addresses(void *context, int ifindex, int af, void **ret);
int local_gateways(void *context, int ifindex, int af, void **ret);
int local_outbounds(void *context, int ifindex, int af, void **ret);
int copy_rights_with_fallback(int fdf, int fdt, const char *patht);
int probe_filesystem_full(int fd, const char *path, uint64_t offset, uint64_t size,
                          int restrict_fstypes, char **ret_fstype);
int get_common_dissect_directory(char **ret);
int dissect_loop_device(void *loop, const void *verity, const void *mount_options,
                        const void *image_policy, const void *image_filter,
                        unsigned int flags, void **ret);
void *mount_options_free_all(void *options);
void *image_filter_free(void *f);
int image_filter_parse(const char *s, void **ret);
const char *image_type_to_string(int t);
int sd_netlink_call_async(void *rtnl, void *m, void *callback, void *userdata, uint64_t timeout, const char *type);
int sd_netlink_wait(void *rtnl, uint64_t timeout);
int sd_netlink_process(void *rtnl, void **ret);
void *sd_netlink_ref(void *rtnl);
int sd_rtnl_message_new_addr(void *rtnl, void **ret, int type, int ifindex, int family);
int sd_rtnl_message_addr_set_prefixlen(void *m, unsigned char prefixlen);
int sd_rtnl_message_addr_set_scope(void *m, unsigned char scope);
int sd_rtnl_message_addr_get_scope(void *m, unsigned char *ret);
int sd_rtnl_message_addr_get_ifindex(void *m);
int sd_rtnl_message_addr_get_family(void *m);
int sd_rtnl_message_new_link(void *rtnl, void **ret, int type, int ifindex);
int sd_rtnl_message_link_set_flags(void *m, unsigned int flags, unsigned int change);
int sd_rtnl_message_link_get_flags(void *m, unsigned int *ret);
int probe_partition_table(int fd, char **ret_pttype);
int probe_sector_size(int fd, uint32_t *ret);
int copy_file_atomic_at_full(int dir_fdf, const char *from, int dir_fdt, const char *to,
                             mode_t mode, unsigned chattr_flags, unsigned chattr_mask,
                             unsigned int copy_flags, void *progress, void *userdata);
int copy_file_fd_at_full(int dir_fdf, const char *from, int fdt, unsigned int copy_flags,
                         void *progress, void *userdata);
int copy_file_at_full(int dir_fdf, const char *from, int dir_fdt, const char *to,
                      int open_flags, mode_t mode, unsigned chattr_flags, unsigned chattr_mask,
                      unsigned int copy_flags, void *progress, void *userdata);
int pidref_get_capability(const void *pidref, void *ret);
int nfproto_from_string(const char *s);
int nft_set_source_from_string(const char *s);
const char *nft_set_source_to_string(int i);
int verity_dissect_and_mount(int src_fd, const char *src, const char *dest,
                             const void *options, const void *image_policy,
                             const void *image_filter, const void *extension_release_data,
                             int required_class, void *verity, int runtime_scope, void **ret_image);
struct mount_attr;
int sd_netlink_message_read_in6_addr(void *m, uint16_t attr_type, void *ret);
int sd_netlink_message_read(void *m, uint16_t attr_type, size_t size, void *ret);
int netlink_message_read_in_addr_union(void *m, unsigned short type, int family, void *ret);
int make_socket_fd(int log_level, const char *address, int type, int flags);
int socket_address_parse(void *a, const char *s);
int sd_rtnl_message_new_route(void *nl, void **ret, uint16_t nlmsg_type, int family, uint8_t protocol);
int sd_rtnl_message_route_set_type(void *m, uint8_t type);
int sd_rtnl_message_route_set_table(void *m, uint8_t table);
int sd_rtnl_message_route_get_dst_prefixlen(void *m, uint8_t *ret);
int sd_rtnl_message_route_get_src_prefixlen(void *m, uint8_t *ret);
int sd_rtnl_message_route_get_table(void *m, uint8_t *ret);
int sd_rtnl_message_route_get_family(void *m, int *ret);
int mq_unlink(const char *name);
void *in_addr_full_free(void *a);
int in_addr_full_new(int family, const void *a, uint16_t port, int ifindex, const char *server_name, void **ret);
int sd_netlink_get_event(void *nl, void **ret);
int sd_netlink_attach_event(void *nl, void *e, uint64_t priority);
int sd_netlink_add_match(void *nl, uint16_t type, void *callback, void *userdata);
int image_discover(int scope, int cls, const char *root, void **ret);
int image_read_metadata(void *image, int root_fd, const char *root);
int verity_settings_load(void *verity, const char *image, const char *image_path, const char *root_hash, const char *root_hash_sig);
int dissected_image_mount_and_warn(void *image, const char *where, uid_t uid_shift, uid_t uid_range, int userns_fd, unsigned int flags);
int image_to_json(void *image, unsigned int flags, void **ret);
int sd_sock_diag_message_new_unix_dump(void *sock_diag, void **ret, int family);
int sd_sock_diag_message_get_unix(void *m, void **ret);
int dlopen_bpf(int log_level);
int dlopen_libpam(int log_level);
int loopback_setup(void);
int nfproto_is_valid(int nfproto);
int sd_nfnl_socket_open(void **ret);
int nft_set_element_modify_any(void *nl, int protocol, int family, int table, unsigned int operation, const void *element, int element_len, uint8_t *ret);
int nft_set_element_modify_ip(void *nl, int protocol, int family, int table, unsigned int operation, const void *element, uint8_t prefixlen, uint8_t *ret);
int nft_set_element_modify_iprange(void *nl, int protocol, int family, int table, unsigned int operation, const void *prefix, const void *suffix, uint8_t *ret);
int arphrd_from_name(const char *name);
int capability_list_length(void);
const char *capability_to_string(int id);
int capability_set_to_strv(const void *c, char ***ret);
int capability_get_ambient(uint64_t *mask);
int capability_ambient_set_apply(uint64_t mask, int also_inherit);
int capability_bounding_set_drop(uint64_t drop, int keep_first);
int copy_directory_at_full(int fdf, const char *from, int fdt, const char *to,
                           int ignore, unsigned int copy_flags, void *denylist,
                           void *subvolumes, void *p, void *pb, void *u);
int fw_nftables_add_masquerade(void *context, int af, const void *source, const void *destination, unsigned int source_port, unsigned int destination_port, const char *table);
int fw_nftables_add_local_dnat(void *context, int af, int protocol, const void *source, const void *destination, unsigned int source_port, unsigned int destination_port, const void *remote, const void *previous);
int drop_capability(unsigned cap);
int keep_capability(unsigned cap);
int capability_gain_cap_setpcap(void);
int capability_drop_to_ambient(void);
int socket_address_parse_netlink(void *a, const char *s);
int socket_address_is(const void *a, const char *s, int type);
int socket_address_is_netlink(const void *a, const char *s);
int netns_get_nsid(int netnsfd, uint32_t *ret);
int af_unix_get_qlen(int fd, uint32_t *ret);
int in_addr_port_ifindex_name_from_string_auto(const char *s, int *ret_family, void *ret_address, uint16_t *ret_port, int *ret_ifindex, char **ret_server_name);
int image_type_from_string(const char *s);
int drop_privileges(uint64_t keep, uint64_t keep_inheritable, uint64_t keep_ambient);
int capability_get(uint64_t *ret);
int have_inheritable_cap(void);



/* close_range - close all fds from first to last */
int close_range(unsigned int first, unsigned int last, int flags) {
        (void)flags;
#ifdef __FreeBSD__
        /* FreeBSD has closefrom() for the common case (close to max).
         * For bounded ranges we fall back to a loop. */
        if (last >= UINT_MAX || last >= sysconf(_SC_OPEN_MAX))
                closefrom(first);
        else
                for (unsigned int i = first; i <= last; i++)
                        close(i);
        return 0;
#else
        if (last == UINT_MAX) {
                long max = sysconf(_SC_OPEN_MAX);
                if (max < 0) max = 1024;
                for (long i = first; i <= max && i <= last; i++)
                        close(i);
        } else {
                for (unsigned int i = first; i <= last; i++)
                        close(i);
        }
        return 0;
#endif
}

/* getrandom - read random bytes */
ssize_t getrandom(void *buf, size_t buflen, unsigned int flags) {
        (void)flags;
        int fd;
        ssize_t n;
        int saved_errno;

        fd = open("/dev/urandom", O_RDONLY | O_CLOEXEC | O_NOCTTY);
        if (fd < 0)
                fd = open("/dev/random", O_RDONLY | O_CLOEXEC | O_NOCTTY);
        if (fd < 0)
                return errno = ENOSYS, -1;
        n = read(fd, buf, buflen);
        saved_errno = errno;
        close(fd);
        errno = saved_errno;
        if (n < 0 || (size_t)n != buflen)
                return -1;
        return n;
}

/* renameat2 - Linux extension */
int renameat2(int olddirfd, const char *oldpath, int newdirfd, const char *newpath, unsigned int flags) {
        if (flags == 0)
                return renameat(olddirfd, oldpath, newdirfd, newpath);

        if (flags == RENAME_NOREPLACE) {
                int fd = openat(newdirfd, newpath, O_RDONLY | O_CREAT | O_EXCL, 0);
                if (fd < 0)
                        return -1;
                close(fd);
                /* Now do the rename (newpath was just created empty) */
                return renameat(olddirfd, oldpath, newdirfd, newpath);
        }

        return errno = EOPNOTSUPP, -1;
}

/* pidfd_open - return pidfd (Linux-specific) */
int pidfd_open(pid_t pid, unsigned int flags) {
#if defined(__FreeBSD__)
        (void)flags;
        /* FreeBSD: use kqueue to monitor process exit */
        int kq = kqueue();
        if (kq < 0)
                return -1;
        struct kevent kev;
        EV_SET(&kev, pid, EVFILT_PROC, EV_ADD, NOTE_EXIT, 0, NULL);
        int r = kevent(kq, &kev, 1, NULL, 0, NULL);
        if (r < 0) {
                close(kq);
                return -1;
        }
        if (flags & O_CLOEXEC)
                fcntl(kq, F_SETFD, FD_CLOEXEC);
        return kq;
#else
        (void)pid;
        (void)flags;
        return errno = ENOSYS, -1;
#endif
}

/* pidfd_send_signal - send signal via pidfd */
int pidfd_send_signal(int pidfd, int sig, siginfo_t *info, unsigned int flags) {
        (void)pidfd;
        (void)sig;
        (void)info;
        (void)flags;
        return errno = ENOSYS, -1;
}

/* gettid — return thread ID (Linux style).
 * FreeBSD does not provide a public gettid() wrapper before 15;
 * we provide a stub that calls the thr_self syscall directly. */
#ifdef __FreeBSD__
#include <sys/thr.h>
#endif
pid_t gettid(void) {
#if defined(__FreeBSD__)
        long tid;
        thr_self(&tid);
        return (pid_t)tid;
#else
        /* Non-FreeBSD BSD (e.g. DragonFly, OpenBSD): return PID as TID */
        return getpid();
#endif
}

/* syncfs — Linux-specific: sync a filesystem referenced by fd.
 * FreeBSD doesn't have this syscall; emulate via fsync on the fd if it's
 * a directory or file, or simply call sync(). */
int syncfs(int fd) {
        (void)fd;
        /* FreeBSD can't sync a single filesystem by fd; do a full sync. */
        sync();
        return 0;
}

/* getdents64 — Linux getdents64 syscall wrapper.
 * FreeBSD provides getdirentries() which has a similar interface. */
ssize_t getdents64(int fd, void *dirp, size_t count) {
#if defined(__FreeBSD__)
        long base = 0;
        return getdirentries(fd, dirp, count, &base);
#else
        (void)fd;
        (void)dirp;
        (void)count;
        return errno = ENOSYS, -1;
#endif
}

/* statx — implement via fstatat() + struct stat → struct statx conversion */
int statx(int dirfd, const char *pathname, int flags,
          unsigned int mask, struct statx *statxbuf) {
        struct stat sb;
        int fstatat_flags, r;

        if (!statxbuf)
                return errno = EFAULT, -1;

        memset(statxbuf, 0, sizeof(*statxbuf));

        /* Translate statx() flags to fstatat() flags.
         * AT_EMPTY_PATH and AT_SYMLINK_NOFOLLOW are the only flags
         * fstatat() understands. On FreeBSD AT_EMPTY_PATH == AT_STATX_DONT_SYNC
         * (both 0x4000) so we can pass them through directly — fstatat()
         * only acts on AT_EMPTY_PATH when pathname is empty. */
        fstatat_flags = flags & (AT_SYMLINK_NOFOLLOW | AT_EMPTY_PATH);

        r = fstatat(dirfd, pathname, &sb, fstatat_flags);
        if (r < 0)
                return errno = errno, -1;

        /* Convert struct stat → struct statx */
        statxbuf->stx_mask = STATX_BASIC_STATS | STATX_BTIME;
        statxbuf->stx_blksize = sb.st_blksize;
        statxbuf->stx_nlink = sb.st_nlink;
        statxbuf->stx_uid = sb.st_uid;
        statxbuf->stx_gid = sb.st_gid;
        statxbuf->stx_mode = sb.st_mode;
        statxbuf->stx_ino = sb.st_ino;
        statxbuf->stx_size = sb.st_size;
        statxbuf->stx_blocks = sb.st_blocks;
        statxbuf->stx_attributes_mask = 0;

        /* Timestamps — FreeBSD struct timespec has (time_t, long) which
         * may differ from statx_timestamp's (int64_t, uint32_t). */
#define SB_TO_STX_TIMESTAMP(sbx, sb_member) do { \
                (sbx).tv_sec = (int64_t)(sb_member).tv_sec; \
                (sbx).tv_nsec = (uint32_t)(sb_member).tv_nsec; \
        } while (0)
        SB_TO_STX_TIMESTAMP(statxbuf->stx_atime, sb.st_atim);
        SB_TO_STX_TIMESTAMP(statxbuf->stx_ctime, sb.st_ctim);
        SB_TO_STX_TIMESTAMP(statxbuf->stx_mtime, sb.st_mtim);
        SB_TO_STX_TIMESTAMP(statxbuf->stx_btime, sb.st_birthtim);
#undef SB_TO_STX_TIMESTAMP

        statxbuf->stx_rdev_major = major(sb.st_rdev);
        statxbuf->stx_rdev_minor = minor(sb.st_rdev);
        statxbuf->stx_dev_major = major(sb.st_dev);
        statxbuf->stx_dev_minor = minor(sb.st_dev);

        /* Only report fields the caller asked for */
        statxbuf->stx_mask &= mask;

        return 0;
}

/* personality — Linux process execution domain (always fails) */
int personality(unsigned long persona) {
        (void)persona;
        return errno = ENOSYS, -1;
}

/* prctl — Linux process control (always fails) */
int prctl(int option, ...) {
        (void)option;
        return errno = ENOSYS, -1;
}

/* glibc provides program_invocation_name / program_invocation_short_name
 * in <errno.h>.  FreeBSD has nothing equivalent.
 * These must be mutable pointers (systemd writes to them via strncpy).
 * We initialize them from getprogname() on FreeBSD. */
char *program_invocation_name = NULL;
char *program_invocation_short_name = NULL;

/* Initialize program_invocation_name from getprogname().
 * This is called by libc startup or can be called explicitly. */
__attribute__((constructor)) static void _init_program_invocation(void) {
        const char *p = getprogname();
        if (p) {
                program_invocation_name = strdup(p);
                program_invocation_short_name = strdup(p);
        }
}

/* Linux-style mount / umount / umount2 wrappers.
 * FreeBSD's mount() has a different signature; these always fail. */
int mount_linux_shim(const char *source, const char *target,
                     const char *fstype, unsigned long flags, const void *data) {
        (void)source; (void)target; (void)fstype; (void)flags; (void)data;
        return errno = ENOSYS, -1;
}

int umount_linux_shim(const char *target) {
        (void)target;
        return errno = ENOSYS, -1;
}

int umount2_linux_shim(const char *target, int flags) {
        (void)target; (void)flags;
        return errno = ENOSYS, -1;
}

/* unshare — Linux-specific namespace syscall. */
int unshare(int flags) {
        (void)flags;
        return errno = ENOSYS, -1;
}

/* kcmp — Linux-specific process comparison syscall. */
int kcmp(pid_t pid1, pid_t pid2, int type, unsigned long idx1, unsigned long idx2) {
        (void)pid1; (void)pid2; (void)type; (void)idx1; (void)idx2;
        return errno = ENOSYS, -1;
}

/* open_by_handle_at — Linux-specific. CGrpFS doesn't support handle-based ops. */
int open_by_handle_at(int mount_fd, struct file_handle *handle, int flags) {
        (void)mount_fd; (void)handle; (void)flags;
        return errno = ENOSYS, -1;
}

/* __clone2 — Linux ia64 (and our BSD fallback) thread/process creation. */
int __clone2(int (*fn)(void *), void *stack_base, size_t stack_size, int flags, void *arg) {
        (void)fn; (void)stack_base; (void)stack_size; (void)flags; (void)arg;
        return errno = ENOSYS, -1;
}

/* pidfd_spawn — glibc 2.39+ extension. Unavailable on FreeBSD. */
int pidfd_spawn(pid_t *pidfd, const char *path,
                const posix_spawn_file_actions_t *file_actions,
                const posix_spawnattr_t *attrp,
                char *const argv[], char *const envp[]) {
        (void)pidfd; (void)path; (void)file_actions; (void)attrp; (void)argv; (void)envp;
        return errno = ENOSYS, -1;
}

/* posix_spawnattr_setcgroup_np — glibc 2.39+ extension. Unavailable on FreeBSD. */
int posix_spawnattr_setcgroup_np(posix_spawnattr_t *attr, int cgroup) {
        (void)attr; (void)cgroup;
        return errno = ENOSYS, -1;
}

/* putpwent — write a passwd entry to stream (Linux-specific). */
int putpwent(const struct passwd *p, FILE *stream) {
        (void)p; (void)stream;
        return errno = ENOSYS, -1;
}

/* fgetpwent — read a passwd entry from stream (Linux-specific). */
struct passwd *fgetpwent(FILE *stream) {
        (void)stream;
        errno = ENOSYS;
        return NULL;
}

/* fgetgrent — read a group entry from stream (Linux-specific). */
struct group *fgetgrent(FILE *stream) {
        (void)stream;
        errno = ENOSYS;
        return NULL;
}

/* putgrent — write a group entry to stream (Linux-specific). */
int putgrent(const struct group *g, FILE *stream) {
        (void)g; (void)stream;
        return errno = ENOSYS, -1;
}

/* putsgent — write a shadow group entry to stream (Linux-specific). */
int putsgent(const struct sgrp *sg, FILE *stream) {
        (void)sg; (void)stream;
        return errno = ENOSYS, -1;
}

/* fgetsgent — read a shadow group entry from stream (Linux-specific). */
struct sgrp *fgetsgent(FILE *stream) {
        (void)stream;
        errno = ENOSYS;
        return NULL;
}

/* rt_tgsigqueueinfo — Linux-specific syscall wrapper. Unavailable on FreeBSD. */
int rt_tgsigqueueinfo(__pid_t tgid, __pid_t tid, int sig, siginfo_t *info) {
        (void)tgid; (void)tid; (void)sig; (void)info;
        return errno = ENOSYS, -1;
}

/* malloc_info — glibc-specific function. Return minimal valid XML as a stub. */
int malloc_info(int options, FILE *stream) {
        (void)options;
        fprintf(stream, "<malloc version=\"1\"/>\n");
        return 0;
}

/* sendfile — Linux-compatible wrapper around FreeBSD's sendfile(2). */
ssize_t _systemd_sendfile(int out_fd, int in_fd, off_t *offset, size_t count);
ssize_t _systemd_sendfile(int out_fd, int in_fd, off_t *offset, size_t count) {
#if defined(__FreeBSD__) || defined(__DragonFly__)
        off_t sbytes;
        int ret = sendfile(in_fd, out_fd, offset ? *offset : 0, count, NULL, &sbytes, 0);
        if (ret == 0) {
                if (offset)
                        *offset += sbytes;
                return (ssize_t)sbytes;
        }
        return -1;
#else
        /* NetBSD exports no FreeBSD-style sendfile(2) (nor one matching the
         * Linux signature): emulate the Linux semantics with a read(2)/write(2)
         * loop. *offset, when given, addresses the input and is advanced by
         * the bytes transferred; otherwise the input's file position moves. */
        uint8_t buf[64 * 1024];
        size_t done = 0;
        int failed = 0;

        while (done < count) {
                size_t want = count - done;
                ssize_t rd, wr = 0;

                if (want > sizeof(buf))
                        want = sizeof(buf);

                if (offset)
                        rd = pread(in_fd, buf, want, *offset + (off_t) done);
                else
                        rd = read(in_fd, buf, want);

                if (rd < 0) {
                        if (errno == EINTR)
                                continue;
                        failed = 1;
                        break;
                }
                if (rd == 0) /* EOF */
                        break;

                while (wr < rd) {
                        ssize_t w = write(out_fd, buf + wr, (size_t) (rd - wr));
                        if (w < 0) {
                                if (errno == EINTR)
                                        continue;
                                failed = 1;
                                break;
                        }
                        wr += w;
                }
                if (wr < rd) /* write error; errno already set */
                        break;

                done += (size_t) rd;
        }

        if (offset)
                *offset += (off_t) done;

        if (failed && done == 0)
                return -1;
        return (ssize_t) done;
#endif
}

/* ── Linux stub implementations ── */

/* shadow password database */
int putspent(const struct spwd *p, FILE *fp) {
        (void)p; (void)fp;
        return errno = ENOSYS, -1;
}
struct spwd *fgetspent(FILE *fp) {
        (void)fp;
        return errno = ENOSYS, NULL;
}
struct spwd *getspnam(const char *name) {
        (void)name;
        return errno = ENOSYS, NULL;
}

/* resource limits */
int prlimit(pid_t pid, int resource,
            const struct rlimit *new_limit, struct rlimit *old_limit) {
        (void)pid; (void)resource; (void)new_limit; (void)old_limit;
        return errno = ENOSYS, -1;
}

#if defined(__NetBSD__)
/* NetBSD has no setresuid(2)/setresgid(2) syscalls, and its getresuid(2)/
 * getresgid(2)-equivalents cannot expose the saved IDs either — the platform
 * offers no way to emulate them fully (setreuid() cannot set the saved set
 * independently). Fail loudly; declared in bsd/unistd.h for callers that expect
 * the Linux interface, all of which handle errors by not changing credentials.
 */
int setresuid(uid_t ruid, uid_t euid, uid_t suid) {
        (void)ruid; (void)euid; (void)suid;
        return errno = ENOSYS, -1;
}

int setresgid(gid_t rgid, gid_t egid, gid_t sgid) {
        (void)rgid; (void)egid; (void)sgid;
        return errno = ENOSYS, -1;
}

int getresuid(uid_t *ruid, uid_t *euid, uid_t *suid) {
        (void)ruid; (void)euid; (void)suid;
        return errno = ENOSYS, -1;
}

int getresgid(gid_t *rgid, gid_t *egid, gid_t *sgid) {
        (void)rgid; (void)egid; (void)sgid;
        return errno = ENOSYS, -1;
}

/* uselocale — see bsd/locale.h: no libc symbol exists, so model switching as a
 * no-op that reports the global locale as current. */
locale_t uselocale(locale_t newloc) {
        (void)newloc;
        return (locale_t) -1;
}

/* malloc_usable_size — NetBSD's <malloc.h> declares it, but its libc exports
 * only the jemalloc-internal __je_malloc_usable_size(); wrap that. */
size_t __je_malloc_usable_size(const void *ptr);
size_t malloc_usable_size(const void *ptr) {
        return __je_malloc_usable_size(ptr);
}
#endif

/* POSIX message queues */
int mq_getattr(int mqdes, struct mq_attr *attr) {
        (void)mqdes; (void)attr;
        return errno = ENOSYS, -1;
}
ssize_t mq_receive(int mqdes, char *msg_ptr, size_t msg_len, unsigned int *msg_prio) {
        (void)mqdes; (void)msg_ptr; (void)msg_len; (void)msg_prio;
        return (errno = ENOSYS), -1;
}

/* current directory */
char *get_current_dir_name(void) {
        return getcwd(NULL, 0);
}

/* file handle operations */
int name_to_handle_at(int dirfd, const char *pathname,
                      struct file_handle *handle, int *mnt_id, int flags) {
        (void)dirfd; (void)pathname; (void)handle; (void)mnt_id; (void)flags;
        return errno = ENOSYS, -1;
}

/* namespace operations */
int setns(int fd, int nstype) {
        (void)fd; (void)nstype;
        return errno = ENOSYS, -1;
}

/* mount API shims */
int fsopen_shim(const char *fsname, unsigned flags) {
        (void)fsname; (void)flags;
        return errno = ENOSYS, -1;
}
int fsconfig_shim(int fd, unsigned cmd, const char *key,
                  const void *value, int aux) {
        (void)fd; (void)cmd; (void)key; (void)value; (void)aux;
        return errno = ENOSYS, -1;
}
int open_tree_shim(int dfd, const char *filename, unsigned flags) {
        (void)dfd; (void)filename; (void)flags;
        return errno = ENOSYS, -1;
}
int fsmount_shim(int fd, unsigned flags, unsigned ms_flags) {
        (void)fd; (void)flags; (void)ms_flags;
        return errno = ENOSYS, -1;
}
int move_mount_shim(int from_dfd, const char *from_pathname,
                    int to_dfd, const char *to_pathname, unsigned flags) {
        (void)from_dfd; (void)from_pathname; (void)to_dfd; (void)to_pathname; (void)flags;
        return errno = ENOSYS, -1;
}
int mount_setattr_shim(int dfd, const char *path, unsigned flags,
                        struct mount_attr *attr, size_t size) {
        (void)dfd; (void)path; (void)flags; (void)attr; (void)size;
        return errno = ENOSYS, -1;
}

int pivot_root_shim(const char *new_root, const char *put_old) {
        (void)new_root; (void)put_old;
        return errno = ENOSYS, -1;
}

ssize_t splice(int fd_in, off_t *off_in, int fd_out, off_t *off_out,
               size_t len, unsigned int flags) {
        (void)fd_in; (void)off_in; (void)fd_out; (void)off_out; (void)len; (void)flags;
        errno = ENOSYS;
        return -1;
}

/* capability (Linux-specific, always return 0 / empty on BSD) */
unsigned cap_last_cap(void);
bool have_effective_cap(unsigned cap);
int capability_set_from_string(const char *s, uint64_t *ret);
const char *statx_mask_one_to_name(unsigned mask);
const char *statx_attribute_to_name(unsigned attr);
bool fs_in_group(const struct statfs *s, const char *const *groups);
const struct statfs *filesystem_sets(size_t *ret_n);

unsigned cap_last_cap(void) {
        return 0;
}
bool have_effective_cap(unsigned cap) {
        (void)cap;
        return false;
}
int capability_set_from_string(const char *s, uint64_t *ret) {
        (void)s;
        if (ret)
                *ret = 0;
        return 0;
}

/* getauxval — read ELF auxiliary vector entry.
 * FreeBSD provides the auxiliary vector via kern.proc.auxv sysctl.
 * We query it for specific AT_* types and fall back to other APIs where possible. */
unsigned long getauxval(unsigned long type);

#include <sys/sysctl.h>

unsigned long getauxval(unsigned long type) {
#ifdef __FreeBSD__
        int mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_AUXV, getpid()};
        char *buf = NULL;
        size_t len = 0;
        /* First query size */
        if (sysctl(mib, 4, NULL, &len, NULL, 0) < 0)
                goto fallback;
        buf = malloc(len);
        if (!buf)
                goto fallback;
        if (sysctl(mib, 4, buf, &len, NULL, 0) < 0) {
                free(buf);
                goto fallback;
        }
        /* Parse auxiliary vector — each entry is a pair of unsigned long values */
        unsigned long *auxv = (unsigned long *)buf;
        size_t n = len / (2 * sizeof(unsigned long));
        for (size_t i = 0; i < n; i++) {
                unsigned long t = auxv[2 * i];
                unsigned long v = auxv[2 * i + 1];
                if (t == 0) /* AT_NULL */
                        break;
                if (t == type) {
                        free(buf);
                        return v;
                }
        }
        free(buf);
        return 0;
fallback:
        /* Try basic fallbacks for common types */
        switch (type) {
        case AT_PAGESZ:
                return (unsigned long)getpagesize();
        case AT_UID:
                return (unsigned long)getuid();
        case AT_EUID:
                return (unsigned long)geteuid();
        case AT_GID:
                return (unsigned long)getgid();
        case AT_EGID:
                return (unsigned long)getegid();
        default:
                return 0;
        }
#else
        if (type == AT_RANDOM) {
                /* NetBSD exports no getauxval(3) and no elf_aux_info(3) either,
                 * and the kernel's aux vector is not readable from userland, so
                 * every probe reports "not present" (0). AT_RANDOM is the
                 * exception: callers memcpy() 16 bytes from the address it
                 * returns without a NULL check, so hand out a process-stable
                 * buffer of kernel-grade random bytes instead. */
                static unsigned char random16[16];
                static bool initialized;

                if (!__atomic_load_n(&initialized, __ATOMIC_ACQUIRE)) {
                        arc4random_buf(random16, sizeof random16);
                        __atomic_store_n(&initialized, true, __ATOMIC_RELEASE);
                }

                return (unsigned long) (uintptr_t) random16;
        }

        (void)type;
        return 0;
#endif
}

/* statx strings (Linux-specific, return NULL on BSD) */
const char *statx_mask_one_to_name(unsigned mask) {
        (void)mask;
        return NULL;
}
const char *statx_attribute_to_name(unsigned attr) {
        (void)attr;
        return NULL;
}

/* filesystem type helpers (Linux-specific, always return false / empty on BSD) */
bool fs_in_group(const struct statfs *s, const char *const *groups) {
        (void)s; (void)groups;
        return false;
}
const struct statfs *filesystem_sets(size_t *ret_n) {
        (void)ret_n;
        return NULL;
}

/* Linux syscall stubs */
int fchmodat2(int dirfd, const char *path, mode_t mode, int flags) {
        (void)dirfd; (void)path; (void)mode; (void)flags;
        errno = ENOSYS;
        return -1;
}

int openat2(int dfd, const char *filename, const struct open_how *how, size_t usize) {
        (void)dfd; (void)filename; (void)how; (void)usize;
        errno = ENOSYS;
        return -1;
}

int fallocate(int fd, int mode, off_t offset, off_t len) {
        /* Only support mode=0 (equivalent to posix_fallocate).
         * Other flags like FALLOC_FL_KEEP_SIZE are Linux-specific. */
        if (mode != 0) {
                errno = EOPNOTSUPP;
                return -1;
        }
        int r = posix_fallocate(fd, offset, len);
        if (r != 0) {
                errno = r;
                return -1;
        }
        return 0;
}

/* pthread_create stub — FreeBSD needs explicit -lpthread linking */
int pthread_create(pthread_t *thread, const pthread_attr_t *attr,
                   void *(*start_routine)(void *), void *arg) {
        (void)thread; (void)attr; (void)start_routine; (void)arg;
        errno = ENOSYS;
        return -1;
}

/* GNU extension: parse_printf_format — parse printf format string */
unsigned int parse_printf_format(const char *fmt, size_t n, int *types) {
        (void)fmt; (void)n; (void)types;
        return 0;
}

/* capability_to_name — Linux capability name lookup */
const char *capability_to_name(int cap) {
        (void)cap;
        return NULL;
}

/* Netlink utility stubs (sd-netlink excluded on BSD) */
int rtnl_resolve_ifname_full(
                struct sd_netlink **rtnl,
                ResolveInterfaceNameFlag flags,
                const char *name,
                char **ret_name,
                char ***ret_altnames) {
        (void)rtnl; (void)flags; (void)name; (void)ret_name; (void)ret_altnames;
        return -ENOSYS;
}

int rtnl_get_link_info_full(
                struct sd_netlink **rtnl,
                int ifindex,
                char **ret_name,
                char ***ret_altnames,
                unsigned short *ret_iftype,
                unsigned *ret_flags,
                char **ret_kind,
                struct hw_addr_data *ret_hw_addr,
                struct hw_addr_data *ret_permanent_hw_addr) {
        (void)rtnl; (void)ifindex; (void)ret_name; (void)ret_altnames;
        (void)ret_iftype; (void)ret_flags; (void)ret_kind;
        (void)ret_hw_addr; (void)ret_permanent_hw_addr;
        return -ENOSYS;
}

/* Global environ — POSIX.1 requires this from <unistd.h> but FreeBSD may not
 * export it when _GNU_SOURCE is defined. NetBSD's libc exports it outright, and
 * the link with -Wl,--warn-common --fatal-warnings rejects the redundant weak
 * override ("common environ is overridden"), so leave it alone there. */
#if !defined(__NetBSD__)
char **environ __attribute__((weak));
#endif

/* pthread_once — FreeBSD's libc threading dispatch uses a jtable
 * mechanism. The default entries may not handle PTHREAD_ONCE_INIT's
 * NULL mutex correctly, returning EINVAL. Provide our own using
 * GCC/Clang atomic builtins (no library dependency).
 * NetBSD is excluded: its pthread_once_t has no `state` member (the
 * struct is `pto_mutex`/`pto_done`), and libpthread exports a working
 * pthread_once(). */
#if !defined(__NetBSD__)
int pthread_once(pthread_once_t *once_control, void (*init_routine)(void)) {
        static volatile int g_once_lock = 0;

        if (!once_control || !init_routine)
                return EINVAL;

        while (__sync_lock_test_and_set(&g_once_lock, 1))
                ; /* spin */

        __sync_synchronize();

        if (once_control->state == PTHREAD_NEEDS_INIT) {
                init_routine();
                once_control->state = PTHREAD_DONE_INIT;
        }

        __sync_lock_release(&g_once_lock);
        return 0;
}
#endif /* !__NetBSD__ */

/* pthread_setaffinity_np — set thread CPU affinity.
 * On FreeBSD we use cpuset_setaffinity(). For non-self threads
 * we currently only support the calling thread. */
int pthread_setaffinity_np(pthread_t thread, size_t cpusetsize,
                           const cpu_set_t *cpuset) {
#ifdef __FreeBSD__
        if (!pthread_equal(thread, pthread_self())) {
                /* Cannot easily map arbitrary pthread_t to FreeBSD TID */
                errno = ENOSYS;
                return -1;
        }
        return cpuset_setaffinity(CPU_LEVEL_WHICH, CPU_WHICH_TID,
                                  (id_t)pthread_getthreadid_np(),
                                  cpusetsize < sizeof(cpuset_t) ? cpusetsize : sizeof(cpuset_t),
                                  (const cpuset_t *)cpuset);
#else
        (void)thread; (void)cpusetsize; (void)cpuset;
        return errno = ENOSYS, -1;
#endif
}

/* pthread_setname_np — set thread name.
 * FreeBSD provides pthread_set_name_np() in <pthread_np.h> but the cross
 * toolchain may not have it in libc. We use dlsym to call it if available.
 * NetBSD is excluded: its libc exports a three-argument pthread_setname_np(),
 * so defining a two-argument one here would clash with the declaration in
 * <pthread.h>; the two-argument call sites are routed to it through the macro
 * in bsd/pthread.h instead. */
#if !defined(__NetBSD__)
int pthread_setname_np(pthread_t thread, const char *name) {
#ifdef __FreeBSD__
        /* Look up pthread_set_name_np dynamically so we work with both
         * FreeBSD versions that have it and those that don't. */
        static void (*real_pthread_set_name_np)(pthread_t, const char *) = NULL;
        if (!real_pthread_set_name_np) {
                real_pthread_set_name_np = (void (*)(pthread_t, const char *))
                        dlsym(RTLD_DEFAULT, "pthread_set_name_np");
        }
        if (real_pthread_set_name_np)
                real_pthread_set_name_np(thread, name);
        return 0;
#else
        (void)thread; (void)name;
        return 0;
#endif
}
#endif /* !__NetBSD__ */

/* copy_tree_at_full — from copy.c (excluded on BSD). */
int copy_tree_at_full(int fdf, const char *from, int fdt, const char *to,
                      uid_t override_uid, gid_t override_gid,
                      unsigned int copy_flags, uint64_t ts_clamp, void *denylist,
                      void *subvolumes,
                      void *progress_path, void *progress_bytes,
                      void *userdata) {
        (void)fdf; (void)from; (void)fdt; (void)to;
        (void)override_uid; (void)override_gid; (void)copy_flags; (void)ts_clamp;
        (void)denylist; (void)subvolumes; (void)progress_path;
        (void)progress_bytes; (void)userdata;
        errno = ENOSYS;
        return -1;
}

/* copy_times_full — from copy.c (excluded on BSD). */
int copy_times_full(int fdf, int fdt, unsigned int flags, uint64_t ts_clamp) {
        struct stat st;
        struct timespec times[2];

        (void) flags;

        if (fstat(fdf, &st) < 0)
                return -errno;

        /* ts_clamp == UINT64_MAX (USEC_INFINITY) means no upper bound on timestamps. */
        if (ts_clamp == UINT64_MAX) {
                times[0] = st.st_atim;
                times[1] = st.st_mtim;
        } else {
                struct timespec clamp_ts;

                clamp_ts.tv_sec = (time_t) (ts_clamp / 1000000);
                clamp_ts.tv_nsec = (long) ((ts_clamp % 1000000) * 1000);

                times[0] = (st.st_atim.tv_sec < clamp_ts.tv_sec ||
                            (st.st_atim.tv_sec == clamp_ts.tv_sec && st.st_atim.tv_nsec < clamp_ts.tv_nsec))
                        ? st.st_atim : clamp_ts;
                times[1] = (st.st_mtim.tv_sec < clamp_ts.tv_sec ||
                            (st.st_mtim.tv_sec == clamp_ts.tv_sec && st.st_mtim.tv_nsec < clamp_ts.tv_nsec))
                        ? st.st_mtim : clamp_ts;
        }

        if (futimens(fdt, times) < 0)
                return -errno;

        return 0;
}

/* image_path_lock — from discover-image.c (excluded on BSD). */
int image_path_lock(int scope, const char *path, int operation,
                    void *global, void *local) {
        (void)scope; (void)path; (void)operation; (void)global; (void)local;
        return -ENOSYS;
}

/* Capability utility stubs (Linux-specific) */
unsigned long capability_from_name(const char *name) {
        (void)name;
        return 0;
}
int capability_set_to_string(const void *c, char **ret) {
        (void)c;
        *ret = NULL;
        return -ENOSYS;
}
int capability_set_to_string_negative(const void *c, char **ret) {
        (void)c;
        *ret = NULL;
        return -ENOSYS;
}

/* sd-netlink stubs (libsystemd sd-netlink excluded on BSD) */
int sd_netlink_open(void **ret) {
        (void)ret;
        return -ENOSYS;
}
int sd_netlink_call(void *rtnl, void *m, uint64_t timeout, void **ret_reply) {
        (void)rtnl; (void)m; (void)timeout; (void)ret_reply;
        return -ENOSYS;
}
int sd_netlink_message_get_errno(void *m) {
        (void)m;
        return -ENOSYS;
}
int sd_netlink_message_get_type(void *m, uint16_t *type) {
        (void)m; (void)type;
        return -ENOSYS;
}
void *sd_netlink_message_next(void *m) {
        (void)m;
        return NULL;
}
int sd_netlink_message_read_u32(void *m, unsigned short attr, uint32_t *ret) {
        (void)m; (void)attr; (void)ret;
        return -ENOSYS;
}
int sd_netlink_message_read_data(void *m, unsigned short attr, size_t *ret_size, void **ret_data) {
        (void)m; (void)attr; (void)ret_size; (void)ret_data;
        return -ENOSYS;
}
int sd_netlink_message_append_s32(void *m, unsigned short attr, int32_t val) {
        (void)m; (void)attr; (void)val;
        return -ENOSYS;
}
void *sd_netlink_message_unref(void *m) {
        (void)m;
        return NULL;
}
void *sd_netlink_unref(void *rtnl) {
        (void)rtnl;
        return NULL;
}
int sd_rtnl_message_new_nsid(void *rtnl, void **ret, uint16_t type, int ifindex) {
        (void)rtnl; (void)ret; (void)type; (void)ifindex;
        return -ENOSYS;
}
int sd_sock_diag_socket_open(void) {
        return -ENOSYS;
}
int sd_sock_diag_message_new_unix(void *sock_diag, void **ret, int family) {
        (void)sock_diag; (void)ret; (void)family;
        return -ENOSYS;
}
int sd_netlink_message_open_container(void *m, uint16_t attr_type) {
        (void)m; (void)attr_type;
        return -ENOSYS;
}
int sd_netlink_message_close_container(void *m) {
        (void)m;
        return -ENOSYS;
}
int sd_netlink_message_append_data(void *m, uint16_t attr_type, const void *data, size_t len) {
        (void)m; (void)attr_type; (void)data; (void)len;
        return -ENOSYS;
}

/* arphrd_to_name — ARP hardware type to string.
 * Linux <linux/if_arp.h> provides the constants; we build a static table. */
static const struct {
        int id;
        const char *name;
} arphrd_names[] = {
        { ARPHRD_NETROM,            "NETROM" },
        { ARPHRD_ETHER,             "ETHER" },
        { ARPHRD_EETHER,            "EETHER" },
        { ARPHRD_AX25,              "AX25" },
        { ARPHRD_PRONET,            "PRONET" },
        { ARPHRD_CHAOS,             "CHAOS" },
        { ARPHRD_IEEE802,           "IEEE802" },
        { ARPHRD_ARCNET,            "ARCNET" },
        { ARPHRD_APPLETLK,          "APPLETLK" },
        { ARPHRD_DLCI,              "DLCI" },
        { ARPHRD_ATM,               "ATM" },
        { ARPHRD_METRICOM,          "METRICOM" },
        { ARPHRD_IEEE1394,          "IEEE1394" },
        { ARPHRD_EUI64,             "EUI64" },
        { ARPHRD_INFINIBAND,        "INFINIBAND" },
        { ARPHRD_SIT,               "SIT" },
        { ARPHRD_IPGRE,             "IPGRE" },
        { ARPHRD_TUNNEL,            "TUNNEL" },
        { ARPHRD_TUNNEL6,           "TUNNEL6" },
        { ARPHRD_LOOPBACK,          "LOOPBACK" },
        { ARPHRD_LOCALTLK,          "LOCALTLK" },
        { ARPHRD_PPP,               "PPP" },
        { ARPHRD_CISCO,             "CISCO" },
        { ARPHRD_RAWHDLC,           "RAWHDLC" },
        { ARPHRD_IP6TUNNEL,         "IP6TUNNEL" },
        { ARPHRD_SLIP,              "SLIP" },
        { ARPHRD_CSLIP,             "CSLIP" },
        { ARPHRD_SLIP6,             "SLIP6" },
        { ARPHRD_CSLIP6,            "CSLIP6" },
        { ARPHRD_RSRVD,             "RSRVD" },
        { ARPHRD_ADAPT,             "ADAPT" },
        { ARPHRD_ROSE,              "ROSE" },
        { ARPHRD_X25,               "X25" },
        { ARPHRD_HWX25,             "HWX25" },
        { ARPHRD_PIMREG,            "PIMREG" },
        { ARPHRD_IRDA,              "IRDA" },
        { ARPHRD_FCPP,              "FCPP" },
        { ARPHRD_FCAL,              "FCAL" },
        { ARPHRD_FCPL,              "FCPL" },
        { ARPHRD_FCFABRIC,          "FCFABRIC" },
        { ARPHRD_IEEE80211,         "IEEE80211" },
        { ARPHRD_IEEE80211_PRISM,   "IEEE80211_PRISM" },
        { ARPHRD_IEEE80211_RADIOTAP,"IEEE80211_RADIOTAP" },
        { ARPHRD_IEEE802154,        "IEEE802154" },
        { ARPHRD_IEEE802154_MONITOR,"IEEE802154_MONITOR" },
        { ARPHRD_PHONET,            "PHONET" },
        { ARPHRD_PHONET_PIPE,       "PHONET_PIPE" },
        { ARPHRD_CAIF,              "CAIF" },
        { ARPHRD_IP6GRE,            "IP6GRE" },
        { ARPHRD_NETLINK,           "NETLINK" },
        { ARPHRD_6LOWPAN,           "6LOWPAN" },
        { ARPHRD_VSOCKMON,          "VSOCKMON" },
        { ARPHRD_MACSEC,            "MACSEC" },
        { ARPHRD_NONE,              "NONE" },
        { ARPHRD_VOID,              "VOID" },
};

const char *arphrd_to_name(int id) {
        for (size_t i = 0; i < sizeof(arphrd_names) / sizeof(arphrd_names[0]); i++) {
                if (arphrd_names[i].id == id)
                        return arphrd_names[i].name;
        }
        return NULL;
}

/* arphrd_to_hw_addr_len — from basic/arphrd-util.c
 * Returns the hardware address length for ARPHRD types. */
int arphrd_to_hw_addr_len(int id) {
        switch (id) {
        case ARPHRD_ETHER:
                return 6; /* ETH_ALEN */
        case ARPHRD_INFINIBAND:
                return 20; /* INFINIBAND_ALEN */
        case ARPHRD_TUNNEL:
        case ARPHRD_SIT:
        case ARPHRD_IPGRE:
                return 4; /* sizeof(struct in_addr) */
        case ARPHRD_TUNNEL6:
        case ARPHRD_IP6GRE:
                return 16; /* sizeof(struct in6_addr) */
        default:
                return 0;
        }
}

/* copy_bytes_full — from copy.c (excluded on BSD).
 * Simple read/write loop; no reflink/sendfile/hole optimizations. */
#define CBF_SEEK0_SOURCE (1 << 23)
#define CBF_SEEK0_TARGET (1 << 24)
#define CBF_SIGINT       (1 << 6)
#define CBF_SIGTERM      (1 << 7)
#define CBF_TRUNCATE     (1 << 16)
#define CBF_FSYNC        (1 << 10)

int copy_bytes_full(int fdf, int fdt, uint64_t max_bytes, unsigned int copy_flags,
                    void **ret_remains, size_t *ret_remains_size,
                    void *progress, void *userdata) {
        typedef int (*progress_fn_t)(uint64_t, uint64_t, void *);
        progress_fn_t cb = (progress_fn_t)progress;
        uint64_t copied_total = 0;
        struct timespec start_ts;

        if (ret_remains)
                *ret_remains = NULL;
        if (ret_remains_size)
                *ret_remains_size = 0;

        if ((copy_flags & CBF_SEEK0_SOURCE) && lseek(fdf, 0, SEEK_SET) < 0)
                return -errno;
        if ((copy_flags & CBF_SEEK0_TARGET) && lseek(fdt, 0, SEEK_SET) < 0)
                return -errno;

        if (cb)
                clock_gettime(CLOCK_MONOTONIC, &start_ts);

        for (;;) {
                uint8_t buf[65536];
                size_t m = sizeof(buf);
                ssize_t n, written, w;

                if (max_bytes <= 0)
                        break;

                if (max_bytes != UINT64_MAX && m > max_bytes)
                        m = max_bytes;

                /* Note that CBF_SIGINT/CBF_SIGTERM are accepted but not acted upon: detecting
                 * pending signals would need signalfd/sigpending, which is overkill here. */

                n = read(fdf, buf, m);
                if (n < 0)
                        return -errno;
                if (n == 0)
                        break; /* EOF */

                for (written = 0; written < n; written += w) {
                        w = write(fdt, buf + written, (size_t)n - written);
                        if (w < 0) {
                                /* Save remaining data on write failure */
                                size_t remaining = (size_t)n - written;
                                void *rem = NULL;
                                if (ret_remains && remaining > 0) {
                                        rem = malloc(remaining);
                                        if (rem) {
                                                memcpy(rem, buf + written, remaining);
                                                *ret_remains = rem;
                                                if (ret_remains_size)
                                                        *ret_remains_size = remaining;
                                        }
                                }
                                return -errno;
                        }
                }

                copied_total += n;

                if (max_bytes != UINT64_MAX)
                        max_bytes -= n;

                if (cb) {
                        struct timespec now_ts;
                        uint64_t elapsed;
                        clock_gettime(CLOCK_MONOTONIC, &now_ts);
                        elapsed = (uint64_t)(now_ts.tv_sec - start_ts.tv_sec) * 1000000 +
                                 (now_ts.tv_nsec - start_ts.tv_nsec) / 1000;
                        uint64_t bps = elapsed > 0 ? copied_total * 1000000 / elapsed : 0;
                        int r = cb(copied_total, bps, userdata);
                        if (r < 0)
                                return r;
                }
        }

        if ((copy_flags & CBF_TRUNCATE)) {
                off_t pos = lseek(fdt, 0, SEEK_CUR);
                if (pos >= 0 && ftruncate(fdt, pos) < 0)
                        return -errno;
        }

        if ((copy_flags & CBF_FSYNC) && fsync(fdt) < 0)
                return -errno;

        /* Return 0 = EOF, 1 = stopped by max_bytes */
        return max_bytes > 0 ? 0 : 1;
}
#undef CBF_SEEK0_SOURCE
#undef CBF_SEEK0_TARGET
#undef CBF_SIGINT
#undef CBF_SIGTERM
#undef CBF_TRUNCATE
#undef CBF_FSYNC

/* dissect-image stubs (dissect-image.c excluded on BSD) */
void *dissected_image_unref(void *m) {
        (void)m;
        return NULL;
}
int dissect_image_file_and_warn(const char *path, const void *verity, const void *mount_options,
                                const void *image_policy, const void *image_filter,
                                unsigned int flags, void **ret) {
        (void)path; (void)verity; (void)mount_options; (void)image_policy;
        (void)image_filter; (void)flags; (void)ret;
        return -ENOSYS;
}
int dissect_loop_device_and_warn(void *loop, const void *verity, const void *mount_options,
                                 const void *image_policy, const void *image_filter,
                                 unsigned int flags, void **ret) {
        (void)loop; (void)verity; (void)mount_options; (void)image_policy;
        (void)image_filter; (void)flags; (void)ret;
        return -ENOSYS;
}
int dissected_image_decrypt(void *m, const char *root, const char *passphrase,
                            const void *verity, const void *image_policy,
                            unsigned int flags) {
        (void)m; (void)root; (void)passphrase; (void)verity; (void)image_policy; (void)flags;
        return -ENOSYS;
}
int dissected_image_mount(void *m, const char *where, uid_t uid_shift, uid_t uid_range,
                          int userns_fd, unsigned int flags) {
        (void)m; (void)where; (void)uid_shift; (void)uid_range; (void)userns_fd; (void)flags;
        return -ENOSYS;
}
int dissected_image_guess_verity_roothash(void *m, void *verity) {
        (void)m; (void)verity;
        return -ENOSYS;
}
int dissected_image_load_verity_sig_partition(void *m, int fd, void *verity) {
        (void)m; (void)fd; (void)verity;
        return -ENOSYS;
}
int dissected_image_relinquish(void *m) {
        (void)m;
        return -ENOSYS;
}

/* dm_verity_require_signatures — from dissect-image.c (excluded on BSD) */
bool dm_verity_require_signatures(void) {
        return false;
}

/* mount_image_privately_full — from dissect-image.c (excluded on BSD);
 * mount_image_privately_interactively() is now a static inline wrapper around this. */
int mount_image_privately_full(const char *image, const void *image_policy,
                               unsigned int flags, const char *passphrase,
                               unsigned int ask_password_flags,
                               char **ret_directory,
                               int *ret_dir_fd, void **ret_loop_device) {
        (void)image; (void)image_policy; (void)flags; (void)passphrase;
        (void)ask_password_flags;
        (void)ret_directory; (void)ret_dir_fd; (void)ret_loop_device;
        return -ENOSYS;
}

void verity_settings_done(void *verity) {
        (void)verity;
}

/* verity_settings_copy — from dissect-image.c (excluded on BSD) */
int verity_settings_copy(void *dest, const void *source) {
        (void)dest; (void)source;
        return -ENOSYS;
}

/* mkdir_foreign_at_full — from dissect-image.c (excluded on BSD) */
int mkdir_foreign_at_full(int parent_fd, const char *name, unsigned int mode,
                          unsigned int xopen_flags, int *ret_directory_fd) {
        (void)parent_fd; (void)name; (void)mode; (void)xopen_flags; (void)ret_directory_fd;
        return -ENOSYS;
}

/* mountfsd stubs */
int mountfsd_connect(void **ret) {
        (void)ret;
        return -ENOSYS;
}
int mountfsd_mount_image_fd(void *vl, int image_fd, int userns_fd,
                            const void *options, const void *image_policy,
                            const void *verity, unsigned int flags, void **ret) {
        (void)vl; (void)image_fd; (void)userns_fd; (void)options;
        (void)image_policy; (void)verity; (void)flags; (void)ret;
        return -ENOSYS;
}
int mountfsd_mount_image_fd_full(void *vl, int image_fd, int userns_fd,
                                 const void *options, const void *image_policy,
                                 const void *verity, unsigned int flags,
                                 int pin_image_policy, void **ret,
                                 void **ret_pinned_image_policy) {
        (void)vl; (void)image_fd; (void)userns_fd; (void)options;
        (void)image_policy; (void)verity; (void)flags; (void)pin_image_policy;
        (void)ret; (void)ret_pinned_image_policy;
        return -ENOSYS;
}
int mountfsd_mount_directory_fd(void *vl, int directory_fd, int userns_fd,
                                unsigned int flags, int *ret_mount_fd) {
        (void)vl; (void)directory_fd; (void)userns_fd; (void)flags; (void)ret_mount_fd;
        return -ENOSYS;
}

/* nl80211_iftype_to_string — from wifi-util.c (excluded on BSD) */
const char *nl80211_iftype_to_string(int i) {
        (void)i;
        return NULL;
}
/* quotactl_fd — from sys/quota.h */
int quotactl_fd(int fd, int cmd, int id, void *addr) {
        (void)fd; (void)cmd; (void)id; (void)addr;
        errno = ENOSYS;
        return -1;
}
/* get_mempolicy / set_mempolicy — from sys/mempolicy.h */
int get_mempolicy(int *mode, unsigned long *nodemask, unsigned long maxnode,
                  void *addr, unsigned long flags) {
        (void)mode; (void)nodemask; (void)maxnode; (void)addr; (void)flags;
        errno = ENOSYS;
        return -1;
}
int set_mempolicy(int mode, const unsigned long *nodemask, unsigned long maxnode) {
        (void)mode; (void)nodemask; (void)maxnode;
        errno = ENOSYS;
        return -1;
}

/* sd_netlink/sd_rtnl stub additions */
int sd_netlink_message_append_u32(void *m, unsigned short attr, uint32_t val) {
        (void)m; (void)attr; (void)val;
        return -ENOSYS;
}
int sd_netlink_message_append_in_addr(void *m, unsigned short attr, const void *in) {
        (void)m; (void)attr; (void)in;
        return -ENOSYS;
}
int sd_netlink_message_append_in6_addr(void *m, unsigned short attr, const void *in6) {
        (void)m; (void)attr; (void)in6;
        return -ENOSYS;
}
int sd_netlink_message_read_in_addr(void *m, unsigned short attr, void *ret) {
        (void)m; (void)attr; (void)ret;
        return -ENOSYS;
}
int sd_netlink_message_set_request_dump(void *m, int dump) {
        (void)m; (void)dump;
        return -ENOSYS;
}
int sd_netlink_call_async(void *rtnl, void *m, void *callback, void *userdata, uint64_t timeout, const char *type) {
        (void)rtnl; (void)m; (void)callback; (void)userdata; (void)timeout; (void)type;
        return -ENOSYS;
}
int sd_netlink_wait(void *rtnl, uint64_t timeout) {
        (void)rtnl; (void)timeout;
        return -ENOSYS;
}
int sd_netlink_process(void *rtnl, void **ret) {
        (void)rtnl; (void)ret;
        return -ENOSYS;
}
void *sd_netlink_ref(void *rtnl) {
        (void)rtnl;
        return NULL;
}
int sd_rtnl_message_new_addr(void *rtnl, void **ret, int type, int ifindex, int family) {
        (void)rtnl; (void)ret; (void)type; (void)ifindex; (void)family;
        return -ENOSYS;
}
int sd_rtnl_message_addr_set_prefixlen(void *m, unsigned char prefixlen) {
        (void)m; (void)prefixlen;
        return -ENOSYS;
}
int sd_rtnl_message_addr_set_scope(void *m, unsigned char scope) {
        (void)m; (void)scope;
        return -ENOSYS;
}
int sd_rtnl_message_addr_get_scope(void *m, unsigned char *ret) {
        (void)m; (void)ret;
        return -ENOSYS;
}
int sd_rtnl_message_addr_get_ifindex(void *m) {
        (void)m;
        return -ENOSYS;
}
int sd_rtnl_message_addr_get_family(void *m) {
        (void)m;
        return -ENOSYS;
}
int sd_rtnl_message_new_link(void *rtnl, void **ret, int type, int ifindex) {
        (void)rtnl; (void)ret; (void)type; (void)ifindex;
        return -ENOSYS;
}
int sd_rtnl_message_link_set_flags(void *m, unsigned int flags, unsigned int change) {
        (void)m; (void)flags; (void)change;
        return -ENOSYS;
}
int sd_rtnl_message_link_get_flags(void *m, unsigned int *ret) {
        (void)m; (void)ret;
        return -ENOSYS;
}
int probe_partition_table(int fd, char **ret_pttype) {
        /* Probes for GPT or MBR ("dos") partition table by reading
         * the first two sectors from the device. Matches the signature
         * from dissect-image.h: returns "gpt", "dos", or NULL. */
        uint8_t sector0[512], sector1[512];
        ssize_t n;

        assert(fd >= 0);
        assert(ret_pttype);

        *ret_pttype = NULL;

        /* Read LBA 0 — MBR / protective MBR */
        n = pread(fd, sector0, sizeof(sector0), 0);
        if (n < 0)
                return -errno;
        if ((size_t)n < sizeof(sector0))
                return 0; /* device too small for any table */

        /* Check for MBR signature 0xAA55 at offset 510 */
        if (sector0[510] != 0x55 || sector0[511] != 0xAA)
                return 0; /* no MBR signature → no partition table */

        /* Check for GPT: read LBA 1 (GPT header) */
        n = pread(fd, sector1, sizeof(sector1), 512);
        if (n < 0)
                return -errno;
        if ((size_t)n >= sizeof(sector1) &&
            memcmp(sector1, "EFI PART", 8) == 0) {
                *ret_pttype = strdup("gpt");
                if (!*ret_pttype)
                        return -ENOMEM;
                return 0;
        }

        /* Valid MBR but not GPT → "dos" */
        *ret_pttype = strdup("dos");
        if (!*ret_pttype)
                return -ENOMEM;
        return 0;
}
int probe_sector_size(int fd, uint32_t *ret) {
#ifdef __FreeBSD__
        u_int sector_size;
        if (ioctl(fd, DIOCGSECTORSIZE, &sector_size) < 0)
                return -errno;
        *ret = sector_size;
        return 0;
#else
        (void)fd;
        *ret = 512;
        return 0;
#endif
}

/* copy_file_* stubs — from copy.c (excluded on BSD) */
int copy_file_atomic_at_full(int dir_fdf, const char *from, int dir_fdt, const char *to,
                             mode_t mode, unsigned chattr_flags, unsigned chattr_mask,
                             unsigned int copy_flags, void *progress, void *userdata) {
        (void)dir_fdf; (void)from; (void)dir_fdt; (void)to; (void)mode;
        (void)chattr_flags; (void)chattr_mask; (void)copy_flags; (void)progress; (void)userdata;
        return -ENOSYS;
}
int copy_file_fd_at_full(int dir_fdf, const char *from, int fdt, unsigned int copy_flags,
                          void *progress, void *userdata) {
        int fdf, r;

        fdf = openat(dir_fdf, from, O_RDONLY | O_CLOEXEC | O_NOCTTY);
        if (fdf < 0)
                return -errno;

        r = copy_bytes_full(fdf, fdt, UINT64_MAX, copy_flags,
                            NULL, NULL, progress, userdata);
        if (r < 0) {
                close(fdf);
                return r;
        }

        /* Copy timestamps if target is a regular file */
        struct stat src_st, dst_st;
        if (fstat(fdf, &src_st) == 0 && fstat(fdt, &dst_st) == 0 && S_ISREG(dst_st.st_mode)) {
                struct timespec ts[2] = { src_st.st_atim, src_st.st_mtim };
                (void)futimens(fdt, ts);
        }

        /* Fsync (COPY_FSYNC = 1 << 10, COPY_FSYNC_FULL = 1 << 11) */
        if (copy_flags & (1 << 10)) {
                if (copy_flags & (1 << 11))
                        (void)fsync(fdt); /* full — simplified, same as plain fsync */
                else
                        (void)fsync(fdt);
        }

        close(fdf);
        return 0;
}
int copy_file_at_full(int dir_fdf, const char *from, int dir_fdt, const char *to,
                      int open_flags, mode_t mode, unsigned chattr_flags, unsigned chattr_mask,
                      unsigned int copy_flags, void *progress, void *userdata) {
        (void)dir_fdf; (void)from; (void)dir_fdt; (void)to; (void)open_flags; (void)mode;
        (void)chattr_flags; (void)chattr_mask; (void)copy_flags; (void)progress; (void)userdata;
        return -ENOSYS;
}

/* pidref_get_capability — from capability-util.c */
int pidref_get_capability(const void *pidref, void *ret) {
        (void)pidref; (void)ret;
        return -ENOSYS;
}

/* nftables/nfproto stubs — from firewall-util.c (excluded on BSD) */
int nfproto_from_string(const char *s) {
        (void)s;
        return -ENOSYS;
}
int nft_set_source_from_string(const char *s) {
        (void)s;
        return -ENOSYS;
}
const char *nft_set_source_to_string(int i) {
        (void)i;
        return NULL;
}

/* verity_dissect_and_mount — from dissect-image.c (excluded on BSD) */
int verity_dissect_and_mount(int src_fd, const char *src, const char *dest,
                             const void *options, const void *image_policy,
                             const void *image_filter, const void *extension_release_data,
                             int required_class, void *verity, int runtime_scope, void **ret_image) {
        (void)src_fd; (void)src; (void)dest; (void)options; (void)image_policy;
        (void)image_filter; (void)extension_release_data; (void)required_class;
        (void)verity; (void)runtime_scope; (void)ret_image;
        return -ENOSYS;
}

/* open_tree_attr_shim — from mount-util.c shim */
int open_tree_attr_shim(int dfd, const char *filename, unsigned int flags, struct mount_attr *attr, size_t size) {
        (void)dfd; (void)filename; (void)flags; (void)attr; (void)size;
        return -ENOSYS;
}

/* sd_netlink_message_read_in6_addr — from sd-netlink */
int sd_netlink_message_read_in6_addr(void *m, uint16_t attr_type, void *ret) {
        (void)m; (void)attr_type; (void)ret;
        return -ENOSYS;
}
int sd_netlink_message_read(void *m, uint16_t attr_type, size_t size, void *ret) {
        (void)m; (void)attr_type; (void)size; (void)ret;
        return -ENOSYS;
}
int netlink_message_read_in_addr_union(void *m, unsigned short type, int family, void *ret) {
        (void)m; (void)type; (void)family; (void)ret;
        return -ENOSYS;
}
int sd_rtnl_message_new_route(void *nl, void **ret, uint16_t nlmsg_type, int family, uint8_t protocol) {
        (void)nl; (void)ret; (void)nlmsg_type; (void)family; (void)protocol;
        return -ENOSYS;
}
int sd_rtnl_message_route_set_type(void *m, uint8_t type) {
        (void)m; (void)type;
        return -ENOSYS;
}
int sd_rtnl_message_route_set_table(void *m, uint8_t table) {
        (void)m; (void)table;
        return -ENOSYS;
}
int sd_rtnl_message_route_get_dst_prefixlen(void *m, uint8_t *ret) {
        (void)m; (void)ret;
        return -ENOSYS;
}
int sd_rtnl_message_route_get_src_prefixlen(void *m, uint8_t *ret) {
        (void)m; (void)ret;
        return -ENOSYS;
}
int sd_rtnl_message_route_get_table(void *m, uint8_t *ret) {
        (void)m; (void)ret;
        return -ENOSYS;
}
int sd_rtnl_message_route_get_family(void *m, int *ret) {
        (void)m; (void)ret;
        return -ENOSYS;
}
int mq_unlink(const char *name) {
        (void)name;
        errno = ENOSYS;
        return -1;
}

/* in_addr_full_new / in_addr_full_free — from socket-netlink.c */
void *in_addr_full_free(void *a) {
        (void)a;
        return NULL;
}
int in_addr_full_new(int family, const void *a, uint16_t port, int ifindex, const char *server_name, void **ret) {
        (void)family; (void)a; (void)port; (void)ifindex; (void)server_name; (void)ret;
        return -ENOSYS;
}

/* local_addresses / local_gateways / local_outbounds — from local-addresses.c */
int local_addresses(void *context, int ifindex, int af, void **ret) {
        (void)context; (void)ifindex; (void)af; (void)ret;
        return -ENOSYS;
}
int local_gateways(void *context, int ifindex, int af, void **ret) {
        (void)context; (void)ifindex; (void)af; (void)ret;
        return -ENOSYS;
}
int local_outbounds(void *context, int ifindex, int af, void **ret) {
        (void)context; (void)ifindex; (void)af; (void)ret;
        return -ENOSYS;
}

/* copy_rights_with_fallback — from copy.c (excluded on BSD) */
int copy_rights_with_fallback(int fdf, int fdt, const char *patht) {
        struct stat st;

        if (fstat(fdf, &st) < 0)
                return -errno;

        /* Try to set ownership via fchown first */
        if (fchown(fdt, st.st_uid, st.st_gid) < 0) {
                if (errno != EPERM)
                        return -errno;
                /* EPERM is expected for most callers running as non-root;
                 * if a path fallback is available and we have the privilege,
                 * try chown via path */
                if (patht && chown(patht, st.st_uid, st.st_gid) < 0 && errno != EPERM)
                        return -errno;
        }

        if (fchmod(fdt, st.st_mode & 07777) < 0)
                return -errno;

        return 0;
}

/* probe_filesystem_full — detect filesystem type from fd or path.
 * On FreeBSD we use statfs.f_fstypename which gives the native FS type name.
 * The caller compares against Linux magic constants so we translate where possible. */
int probe_filesystem_full(int fd, const char *path, uint64_t offset, uint64_t size,
                          int restrict_fstypes, char **ret_fstype) {
#ifdef __FreeBSD__
        /* We only support probing at offset 0 on real devices/paths (no offset probing) */
        if (offset != 0 || size != 0)
                return -ENOSYS;
        struct statfs s;
        int r;
        if (fd >= 0)
                r = fstatfs(fd, &s);
        else if (path)
                r = statfs(path, &s);
        else
                return -EINVAL;
        if (r < 0)
                return -errno;
        if (ret_fstype) {
                /* statfs.f_fstypename is a char array like "ufs", "zfs", "ext2fs" */
                *ret_fstype = strdup(s.f_fstypename);
                if (!*ret_fstype)
                        return -ENOMEM;
        }
        (void)restrict_fstypes;
        return 0;
#else
        (void)fd; (void)path; (void)offset; (void)size;
        (void)restrict_fstypes; (void)ret_fstype;
        return -ENOSYS;
#endif
}

/* get_common_dissect_directory — from dissect-image.c */
int get_common_dissect_directory(char **ret) {
        char *t;
        int r = 0;

        t = strdup("/run/systemd/dissect-root");
        if (!t)
                return -ENOMEM;

        /* Simple mkdir -p: try final path first, then create parents on ENOENT */
        if (mkdir(t, 0000) < 0) {
                if (errno == EEXIST)
                        goto done;
                if (errno != ENOENT) {
                        r = -errno;
                        goto fail;
                }
                /* Create parent /run/systemd/ (ignore if /run doesn't exist) */
                (void)mkdir("/run", 0755);
                if (mkdir("/run/systemd", 0755) < 0 && errno != EEXIST) {
                        r = -errno;
                        goto fail;
                }
                if (mkdir(t, 0000) < 0 && errno != EEXIST) {
                        r = -errno;
                        goto fail;
                }
        }

done:
        if (ret)
                *ret = t;
        else
                free(t);
        return r;

fail:
        free(t);
        return r;
}

/* dissect_loop_device — from dissect-image.c */
int dissect_loop_device(void *loop, const void *verity, const void *mount_options,
                        const void *image_policy, const void *image_filter,
                        unsigned int flags, void **ret) {
        (void)loop; (void)verity; (void)mount_options; (void)image_policy;
        (void)image_filter; (void)flags; (void)ret;
        return -ENOSYS;
}

/* mount_options_free_all — from dissect-image.c */
void *mount_options_free_all(void *options) {
        (void)options;
        return NULL;
}

/* image_search_path — from discover-image.c (excluded on BSD).
 * _IMAGE_CLASS_MAX = 4 from src/basic/os-util.h. */
const char *const image_search_path[4] = {};

/* image_filter_free — from dissect-image.c */
void *image_filter_free(void *f) {
        (void)f;
        return NULL;
}

/* image_filter_parse — from dissect-image.c */
int image_filter_parse(const char *s, void **ret) {
        (void)s; (void)ret;
        return -ENOSYS;
}

/* image_type_to_string — from discover-image.c (excluded on BSD) */
const char *image_type_to_string(int t) {
        (void)t;
        return NULL;
}

/* make_socket_fd — from socket-netlink.c (excluded on BSD) */
int make_socket_fd(int log_level, const char *address, int type, int flags) {
        (void)log_level; (void)address; (void)type; (void)flags;
        return -ENOSYS;
}

/* socket_address_parse — from socket-netlink.c (excluded on BSD) */
int socket_address_parse(void *a, const char *s) {
        (void)a; (void)s;
        return -ENOSYS;
}

/* sd-netlink stubs */
int sd_netlink_attach_event(void *nl, void *e, uint64_t priority) {
        (void)nl; (void)e; (void)priority;
        return -ENOSYS;
}
int sd_netlink_add_match(void *nl, uint16_t type, void *callback, void *userdata) {
        (void)nl; (void)type; (void)callback; (void)userdata;
        return -ENOSYS;
}
int sd_netlink_get_event(void *nl, void **ret) {
        (void)nl; (void)ret;
        return -ENOSYS;
}

/* image_discover — from discover-image.c (excluded on BSD) */
int image_discover(int scope, int cls, const char *root, void **ret) {
        (void)scope; (void)cls; (void)root; (void)ret;
        return -ENOSYS;
}

/* image_read_metadata — from discover-image.c */
int image_read_metadata(void *image, int root_fd, const char *root) {
        (void)image; (void)root_fd; (void)root;
        return -ENOSYS;
}

/* verity_settings_load — from dissect-image.c */
int verity_settings_load(void *verity, const char *image, const char *image_path, const char *root_hash, const char *root_hash_sig) {
        (void)verity; (void)image; (void)image_path; (void)root_hash; (void)root_hash_sig;
        return -ENOSYS;
}

/* dissected_image_mount_and_warn — from dissect-image.c */
int dissected_image_mount_and_warn(void *image, const char *where, uid_t uid_shift, uid_t uid_range, int userns_fd, unsigned int flags) {
        (void)image; (void)where; (void)uid_shift; (void)uid_range; (void)userns_fd; (void)flags;
        return -ENOSYS;
}

/* image_to_json — from discover-image.c */
int image_to_json(void *image, unsigned int flags, void **ret) {
        (void)image; (void)flags; (void)ret;
        return -ENOSYS;
}

/* sd_sock_diag_message_new_unix_dump — from sd-netlink */
int sd_sock_diag_message_new_unix_dump(void *sock_diag, void **ret, int family) {
        (void)sock_diag; (void)ret; (void)family;
        return -ENOSYS;
}

/* sd_sock_diag_message_get_unix — from sd-netlink */
int sd_sock_diag_message_get_unix(void *m, void **ret) {
        (void)m; (void)ret;
        return -ENOSYS;
}

/* dlopen_bpf — from bpf-util.c (excluded on BSD) */
int dlopen_bpf(int log_level) {
        (void)log_level;
        return -ENOSYS;
}

/* dlopen_libpam — load PAM library.
 * FreeBSD uses OpenPAM which is libpam.so. */
int dlopen_libpam(int log_level) {
        /* OpenPAM on FreeBSD provides libpam.so */
        void *dl = dlopen("libpam.so", RTLD_NOW | RTLD_GLOBAL);
        if (!dl) {
                /* Also try libpam.so on some BSDs */
                dl = dlopen("libpam.so", RTLD_NOW | RTLD_GLOBAL);
        }
        if (!dl) {
                (void)log_level;
                return -ENOSYS;
        }
        return 0;
}

/* loopback_setup — from loopback-setup.c (excluded on BSD).
 * Brings up the loopback interface via ioctl. */
int loopback_setup(void) {
#ifdef __FreeBSD__
        struct ifreq ifr;
        int fd, r = 0;

        fd = socket(AF_INET, SOCK_DGRAM, 0);
        if (fd < 0)
                return -errno;

        strlcpy(ifr.ifr_name, "lo0", sizeof(ifr.ifr_name));

        if (ioctl(fd, SIOCGIFFLAGS, &ifr) < 0) {
                r = -errno;
                goto out;
        }

        if (!(ifr.ifr_flags & IFF_UP)) {
                ifr.ifr_flags |= IFF_UP;
                if (ioctl(fd, SIOCSIFFLAGS, &ifr) < 0) {
                        r = -errno;
                        goto out;
                }
        }

out:
        close(fd);
        return r;
#else
        return -ENOSYS;
#endif
}

/* nfproto_is_valid — from sd-netlink (excluded on BSD) */
int nfproto_is_valid(int nfproto) {
        (void)nfproto;
        return -ENOSYS;
}

/* sd_nfnl_socket_open — from sd-netlink (excluded on BSD) */
int sd_nfnl_socket_open(void **ret) {
        (void)ret;
        return -ENOSYS;
}

/* nft_set_element_modify_any — from firewall-util.c (excluded on BSD) */
int nft_set_element_modify_any(void *nl, int protocol, int family, int table, unsigned int operation, const void *element, int element_len, uint8_t *ret) {
        (void)nl; (void)protocol; (void)family; (void)table; (void)operation;
        (void)element; (void)element_len; (void)ret;
        return -ENOSYS;
}

/* nft_set_element_modify_ip — from firewall-util.c (excluded on BSD) */
int nft_set_element_modify_ip(void *nl, int protocol, int family, int table, unsigned int operation, const void *element, uint8_t prefixlen, uint8_t *ret) {
        (void)nl; (void)protocol; (void)family; (void)table; (void)operation;
        (void)element; (void)prefixlen; (void)ret;
        return -ENOSYS;
}

/* nft_set_element_modify_iprange — from firewall-util.c (excluded on BSD) */
int nft_set_element_modify_iprange(void *nl, int protocol, int family, int table, unsigned int operation, const void *prefix, const void *suffix, uint8_t *ret) {
        (void)nl; (void)protocol; (void)family; (void)table; (void)operation;
        (void)prefix; (void)suffix; (void)ret;
        return -ENOSYS;
}

/* arphrd_from_name — reverse lookup: name to ARPHRD id. */
int arphrd_from_name(const char *name) {
        if (!name)
                return -EINVAL;
        for (size_t i = 0; i < sizeof(arphrd_names) / sizeof(arphrd_names[0]); i++) {
                if (strcasecmp(arphrd_names[i].name, name) == 0)
                        return arphrd_names[i].id;
        }
        return -EINVAL;
}

/* capability_list_length — from capability-list.c (excluded on BSD) */
int capability_list_length(void) {
        return 0;
}

/* capability_set_to_strv — from capability-list.c */
int capability_set_to_strv(const void *c, char ***ret) {
        (void)c; (void)ret;
        return -ENOSYS;
}

/* capability_get_ambient — from capability-util.c (excluded on BSD) */
int capability_get_ambient(uint64_t *mask) {
        (void)mask;
        return -ENOSYS;
}

/* drop_privileges — from capability-util.c */
int drop_privileges(uint64_t keep, uint64_t keep_inheritable, uint64_t keep_ambient) {
        (void)keep; (void)keep_inheritable; (void)keep_ambient;
        return -ENOSYS;
}

/* capability_get — from capability-util.c */
int capability_get(uint64_t *ret) {
        (void)ret;
        return -ENOSYS;
}

/* have_inheritable_cap — from capability-util.c */
int have_inheritable_cap(void) {
        return 0;
}

/* capability_to_string — from capability-list.c (excluded on BSD) */
const char *capability_to_string(int id) {
        (void)id;
        return NULL;
}

/* capability_ambient_set_apply — from capability-util.c */
int capability_ambient_set_apply(uint64_t mask, int also_inherit) {
        (void)mask; (void)also_inherit;
        return -ENOSYS;
}

/* capability_bounding_set_drop — from capability-util.c */
int capability_bounding_set_drop(uint64_t drop, int keep_first) {
        (void)drop; (void)keep_first;
        return -ENOSYS;
}

/* copy_directory_at_full — from copy.c (excluded on BSD) */
int copy_directory_at_full(int fdf, const char *from, int fdt, const char *to,
                           int ignore, unsigned int copy_flags, void *denylist,
                           void *subvolumes, void *p, void *pb, void *u) {
        (void)fdf; (void)from; (void)fdt; (void)to; (void)ignore;
        (void)copy_flags; (void)denylist; (void)subvolumes;
        (void)p; (void)pb; (void)u;
        return -ENOSYS;
}

/* fw_nftables_add_masquerade — from firewall-util.c (excluded on BSD) */
int fw_nftables_add_masquerade(void *context, int af, const void *source, const void *destination, unsigned int source_port, unsigned int destination_port, const char *table) {
        (void)context; (void)af; (void)source; (void)destination;
        (void)source_port; (void)destination_port; (void)table;
        return -ENOSYS;
}

/* fw_nftables_add_local_dnat — from firewall-util.c (excluded on BSD) */
int fw_nftables_add_local_dnat(void *context, int af, int protocol, const void *source, const void *destination, unsigned int source_port, unsigned int destination_port, const void *remote, const void *previous) {
        (void)context; (void)af; (void)protocol; (void)source; (void)destination;
        (void)source_port; (void)destination_port; (void)remote; (void)previous;
        return -ENOSYS;
}

/* drop_capability — from capability-util.c (excluded on BSD) */
int drop_capability(unsigned cap) {
        (void)cap;
        return -ENOSYS;
}

/* keep_capability — from capability-util.c (excluded on BSD) */
int keep_capability(unsigned cap) {
        (void)cap;
        return -ENOSYS;
}

/* capability_gain_cap_setpcap — from capability-util.c (excluded on BSD) */
int capability_gain_cap_setpcap(void) {
        return -ENOSYS;
}

/* capability_drop_to_ambient — from capability-util.c (excluded on BSD) */
int capability_drop_to_ambient(void) {
        return -ENOSYS;
}

/* socket_address_parse_netlink — from socket-netlink.c (excluded on BSD) */
int socket_address_parse_netlink(void *a, const char *s) {
        (void)a; (void)s;
        return -ENOSYS;
}

/* socket_address_is — from socket-netlink.c */
int socket_address_is(const void *a, const char *s, int type) {
        (void)a; (void)s; (void)type;
        return 0;
}

/* socket_address_is_netlink — from socket-netlink.c */
int socket_address_is_netlink(const void *a, const char *s) {
        (void)a; (void)s;
        return 0;
}

/* netns_get_nsid — from socket-netlink.c */
int netns_get_nsid(int netnsfd, uint32_t *ret) {
        (void)netnsfd; (void)ret;
        return -ENOSYS;
}

/* af_unix_get_qlen — from socket-netlink.c */
int af_unix_get_qlen(int fd, uint32_t *ret) {
        (void)fd; (void)ret;
        return -ENOSYS;
}

/* in_addr_port_ifindex_name_from_string_auto — parse "addr:port" or "host:port".
 * On FreeBSD we parse via getaddrinfo. The ret_address is a union in_addr_union
 * (must be at least 16 bytes for in6_addr). */
int in_addr_port_ifindex_name_from_string_auto(const char *s, int *ret_family, void *ret_address, uint16_t *ret_port, int *ret_ifindex, char **ret_server_name) {
#ifdef __FreeBSD__
        if (!s)
                return -EINVAL;

        char *buf = strdup(s);
        if (!buf)
                return -ENOMEM;
        char *colon = strrchr(buf, ']');
        if (!colon)
                colon = strrchr(buf, ':');
        else
                colon = strchr(colon, ':');

        uint16_t port = 0;
        char *host = buf;
        int family_hint = AF_UNSPEC;

        if (colon && colon > buf) {
                *colon = '\0';
                char *end;
                long p = strtol(colon + 1, &end, 10);
                if (end != colon + 1 && *end == '\0' && p > 0 && p <= 65535) {
                        port = (uint16_t)p;
                } else {
                        free(buf);
                        return -EINVAL;
                }
                host = buf;
                if (host[0] == '[') {
                        host++;
                        char *close_bracket = strchr(host, ']');
                        if (close_bracket) {
                                *close_bracket = '\0';
                                family_hint = AF_INET6;
                        }
                }
        }

        struct addrinfo hints = {};
        hints.ai_family = family_hint;
        hints.ai_socktype = SOCK_STREAM;
        hints.ai_flags = AI_NUMERICHOST;

        struct addrinfo *result = NULL;
        int r = getaddrinfo(host, NULL, &hints, &result);
        if (r != 0) {
                hints.ai_family = AF_UNSPEC;
                r = getaddrinfo(host, NULL, &hints, &result);
        }
        if (r != 0) {
                free(buf);
                return -EINVAL;
        }

        if (!result->ai_addr) {
                freeaddrinfo(result);
                free(buf);
                return -EINVAL;
        }

        int family = result->ai_addr->sa_family;
        if (ret_family)
                *ret_family = family;

        if (ret_address) {
                if (family == AF_INET) {
                        struct sockaddr_in *sin = (struct sockaddr_in *)result->ai_addr;
                        memcpy(ret_address, &sin->sin_addr, sizeof(struct in_addr));
                } else if (family == AF_INET6) {
                        struct sockaddr_in6 *sin6 = (struct sockaddr_in6 *)result->ai_addr;
                        memcpy(ret_address, &sin6->sin6_addr, sizeof(struct in6_addr));
                }
        }

        if (ret_port)
                *ret_port = port;
        if (ret_ifindex)
                *ret_ifindex = 0;
        if (ret_server_name)
                *ret_server_name = NULL;

        freeaddrinfo(result);
        free(buf);
        return 0;
#else
        (void)s; (void)ret_family; (void)ret_address; (void)ret_port;
        (void)ret_ifindex; (void)ret_server_name;
        return -ENOSYS;
#endif
}

/* image_type_from_string — from discover-image.c (excluded on BSD) */
int image_type_from_string(const char *s) {
        (void)s;
        return -ENOSYS;
}
