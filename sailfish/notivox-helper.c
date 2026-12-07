/*
 * notivox-helper : copie dans ~/.cache/notivox/ une base protégée de
 * Sailfish OS, pour que le service Notivox puisse la lire :
 *   notivox-helper contacts       le carnet d'adresses (nom de l'appelant)
 *   notivox-helper notifications  les notifications de la Vue Événements
 *   notivox-helper calendar       l'agenda (rendez-vous du jour)
 * Sans argument, c'est le carnet d'adresses.
 *
 * Ces bases sont réservées au groupe « privileged ». Ce programme est
 * installé avec ce groupe (setgid). Il n'accepte que ces trois mots : il
 * ouvre uniquement la base de l'utilisateur qui le lance, abandonne
 * aussitôt le droit « privileged », puis écrit la copie, lisible par cet
 * utilisateur seul. Le service efface la copie dès qu'il l'a lue.
 *
 * The path is opened one directory at a time, never following a link.
 * ~/.local/share/system belongs to the user, who could put a directory or
 * a link of their own in place of "privileged": that directory must
 * therefore belong to the privileged group and not to the user. Below it,
 * the user cannot reach anything (the directory is closed to others).
 *
 * Licence : GPL-3.0-or-later.
 */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define DST "/.cache/notivox/"

struct base {
    const char *word;     /* argument accepté */
    const char *dir;      /* dossier de la base, sous ~/.local/share/system/privileged */
    const char *names[2]; /* la base et son journal (mode WAL) */
    const char *copies[2]; /* noms des copies dans ~/.cache/notivox */
};

static const struct base bases[] = {
    { "contacts", "Contacts/qtcontacts-sqlite",
      { "contacts.db", "contacts.db-wal" },
      { "contacts.db", "contacts.db-wal" } },
    { "notifications", "Notifications",
      { "notifications.db", "notifications.db-wal" },
      { "notifications.db", "notifications.db-wal" } },
    { "calendar", "Calendar/mkcal",
      { "db", "db-wal" },
      { "calendar.db", "calendar.db-wal" } },
};

/* Dossier personnel de l'utilisateur réel, lu dans /etc/passwd. On ne se
 * fie pas à $HOME, que l'appelant contrôle, et on évite getpwuid(), qui
 * fonctionne mal dans un programme lié statiquement. */
static int home_of(uid_t uid, char *out, size_t len)
{
    FILE *f = fopen("/etc/passwd", "r");
    char line[1024];

    if (!f)
        return -1;
    while (fgets(line, sizeof line, f)) {
        char *field[7];
        char *p = line;
        int i;

        for (i = 0; i < 7 && p; i++) {
            field[i] = p;
            p = strchr(p, ':');
            if (p)
                *p++ = 0;
        }
        if (i < 6)
            continue;
        if ((uid_t)strtoul(field[2], NULL, 10) == uid) {
            snprintf(out, len, "%s", field[5]);
            fclose(f);
            return out[0] == '/' ? 0 : -1;
        }
    }
    fclose(f);
    return -1;
}

/* Opens a directory under dirfd, without following a link. */
static int open_dir(int dirfd, const char *name)
{
    return openat(dirfd, name,
                  O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
}

/* Opens dir (a path relative to the user's home, components separated by
 * '/') one component at a time. Returns a directory fd or -1. */
static int open_path(int dirfd, const char *dir)
{
    char part[256];
    int fd = dup(dirfd);

    while (fd >= 0 && *dir) {
        size_t n = strcspn(dir, "/");
        int next;

        if (n == 0 || n >= sizeof part) {
            close(fd);
            return -1;
        }
        memcpy(part, dir, n);
        part[n] = 0;
        dir += n + (dir[n] == '/');
        next = open_dir(fd, part);
        close(fd);
        fd = next;
    }
    return fd;
}

/* The base directory: ~/.local/share/system/privileged, which must be a
 * real directory of the privileged group, not the user's, and not
 * writable by others. */
static int open_privileged(const char *home)
{
    struct stat st;
    int top = open(home, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    int fd;

    if (top < 0)
        return -1;
    fd = open_path(top, ".local/share/system/privileged");
    close(top);
    if (fd < 0)
        return -1;
    if (fstat(fd, &st) != 0 || !S_ISDIR(st.st_mode) ||
            st.st_uid == getuid() || st.st_gid != getegid() ||
            (st.st_mode & S_IWOTH)) {
        close(fd);
        return -1;
    }
    return fd;
}

/* Opens a database file: a regular file only (no FIFO, no device). */
static int open_base(int dirfd, const char *name)
{
    struct stat st;
    int fd = openat(dirfd, name,
                    O_RDONLY | O_NOFOLLOW | O_NONBLOCK | O_CLOEXEC);

    if (fd < 0)
        return -1;
    if (fstat(fd, &st) != 0 || !S_ISREG(st.st_mode)) {
        close(fd);
        return -1;
    }
    return fd;
}

int main(int argc, char **argv)
{
    char home[1024];
    int in[2], i, ok = 0;
    char path[4096];
    const struct base *b = &bases[0];
    const char *const *names;

    if (argc > 1) {
        b = NULL;
        for (i = 0; i < (int)(sizeof bases / sizeof bases[0]); i++)
            if (strcmp(argv[1], bases[i].word) == 0)
                b = &bases[i];
        if (!b)
            return 2;
    }
    names = b->names;

    if (home_of(getuid(), home, sizeof home) != 0)
        return 1;

    in[0] = in[1] = -1;
    {
        int priv = open_privileged(home);
        int dir = priv >= 0 ? open_path(priv, b->dir) : -1;

        for (i = 0; i < 2 && dir >= 0; i++)
            in[i] = open_base(dir, names[i]);
        if (dir >= 0)
            close(dir);
        if (priv >= 0)
            close(priv);
    }

    /* Plus besoin du droit « privileged » : on le rend, y compris le
     * groupe sauvegardé (setgid() seul le garderait). */
    {
        gid_t g = getgid();

        if (setresgid(g, g, g) != 0 || getegid() != g)
            return 1;
    }
    umask(077);

    snprintf(path, sizeof path, "%s/.cache", home);
    mkdir(path, 0700);
    snprintf(path, sizeof path, "%s" DST, home);
    mkdir(path, 0700);

    for (i = 0; i < 2; i++) {
        char tmp[4400], fin[4200];
        char buf[65536];
        ssize_t n;
        int out;

        snprintf(fin, sizeof fin, "%s" DST "%s", home, b->copies[i]);
        if (in[i] < 0) {
            unlink(fin);
            continue;
        }
        snprintf(tmp, sizeof tmp, "%s.tmp", fin);
        out = open(tmp, O_WRONLY | O_CREAT | O_TRUNC | O_NOFOLLOW, 0600);
        if (out < 0)
            continue;
        while ((n = read(in[i], buf, sizeof buf)) > 0)
            if (write(out, buf, n) != n)
                break;
        close(out);
        close(in[i]);
        if (rename(tmp, fin) == 0 && i == 0)
            ok = 1;
    }
    return ok ? 0 : 1;
}
