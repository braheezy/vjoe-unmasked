"""Admission headroom for build files and filesystem entries."""
import os


def storage_health(path):
    stat = os.statvfs(path)
    free_bytes = stat.f_bavail * stat.f_frsize
    free_inodes = stat.f_favail if stat.f_files else None
    reasons = []
    if free_bytes < 2 * 1024 ** 3:
        reasons.append('less than 2 GiB disk space available')
    if free_inodes is not None and free_inodes < 50000:
        reasons.append('fewer than 50,000 free filesystem entries')
    return dict(ok=not reasons, reason='; '.join(reasons),
                free_bytes=free_bytes, free_inodes=free_inodes)
