# Git & Authentication Guide

## SSH Agent Requirements

### 1Password SSH Agent

This repository uses 1Password for SSH key management. Before performing git operations that require SSH authentication (push, pull, fetch from private repos), ensure the 1Password SSH agent is running.

**Check if SSH agent is running:**
```bash
ssh-add -l  # Lists cached keys - if error, agent may not be running
```

**Start 1Password SSH agent:**

1. Open 1Password desktop app
2. Go to **Settings** → **SSH Agent** (or **Developer**)
3. Ensure "Manage SSH keys" is enabled
4. The SSH agent will automatically start when needed

**Or via command line:**
```bash
op ssh start  # Starts 1Password SSH agent
```

### Signs of SSH Agent Not Running

If you see errors like these, the SSH agent is not running:
```
error: 1Password: Could not connect to socket. Is the agent running?
fatal: failed to write commit object
```

```
ssh: Could not resolve hostname github.com: Temporary failure in name resolution
fatal: Could not read from remote repository.
```

## Git Operations Quick Reference

| Operation | Command | SSH Required |
|-----------|---------|--------------|
| Commit | `git commit -m "message"` | No |
| Push | `git push` | Yes |
| Pull | `git pull` | Yes |
| Fetch | `git fetch` | Yes |
| Clone | `git clone` | For private repos |

## Troubleshooting

### Push Fails with "Could not connect to socket"

1. Start 1Password desktop app
2. Start the SSH agent: `op ssh start`
3. Retry the push

### Push Fails with "Temporary failure in name resolution"

This is typically a network/DNS issue, not SSH agent related. Try:
```bash
# Check connectivity
nslookup github.com
# Or
ping github.com
```

### Git Credentials Not Cached

If GitHub credentials are not available, git operations will fail. Use SSH URLs instead:
```bash
git remote set-url origin git@github.com:gdellis/lorapaws32-firmware.git
```

## Workflow Notes

- **Commit** - Local only, does not require SSH
- **Push** - Requires SSH to remote, needed for PRs
- **PR workflow** - Create feature branch, commit, push, then create PR via `gh pr create`

## CI/CD Notes

GitHub Actions uses its own authentication - no SSH agent needed for CI operations. The `GITHUB_TOKEN` is provided via secrets for Actions workflows.
