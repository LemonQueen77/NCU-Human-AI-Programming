param(
    [switch]$DryRun
)

$ErrorActionPreference = 'Continue'

# ---- 目标仓库名（用 base64 存放中文，避免任何编码问题）----
$repoNameB64 = '5Lq65py65Y2P5ZCM5a6e6aqM'
$repoName = [System.Text.Encoding]::UTF8.GetString([System.Convert]::FromBase64String($repoNameB64))

$base = $PSScriptRoot
if (-not $base) { $base = Split-Path -Parent $MyInvocation.MyCommand.Path }

# ---- 找到仓库文件夹（含有 .git 的那个）----
# 依次尝试：脚本所在目录 -> 上级目录 -> 上级目录中同名文件夹 -> 上级目录的其它子文件夹
$candidates = @(
    $base,
    (Split-Path -Parent $base),
    (Join-Path (Split-Path -Parent $base) $repoName)
)
$repoDir = $null
foreach ($c in $candidates) {
    if ($c -and (Test-Path -LiteralPath (Join-Path $c '.git'))) { $repoDir = $c; break }
}
if (-not $repoDir) {
    $parent = Split-Path -Parent $base
    foreach ($d in (Get-ChildItem -LiteralPath $parent -Directory -Force)) {
        if (Test-Path -LiteralPath (Join-Path $d.FullName '.git')) { $repoDir = $d.FullName; break }
    }
}
if (-not $repoDir) {
    Write-Host '[错误] 没有找到仓库文件夹（缺少 .git）。' -ForegroundColor Red
    exit 1
}

Write-Host ''
Write-Host '  ============================================================' -ForegroundColor Cyan
Write-Host '   南昌大学 · 个人课程作品集 · 发布工具' -ForegroundColor Cyan
Write-Host '   课程：人机协同实验' -ForegroundColor Cyan
Write-Host '  ============================================================' -ForegroundColor Cyan
Write-Host ('   仓库目录 : ' + $repoDir)
Write-Host ('   仓库名称 : ' + $repoName)
Write-Host '  ============================================================' -ForegroundColor Cyan
Write-Host ''

Set-Location -LiteralPath $repoDir

# ---- 可选：设置提交者邮箱，让每次提交都显示在你的 GitHub 头像下 ----
$email = $env:GH_EMAIL
if ($email) {
    git config user.email $email
    git commit --amend --reset-author --no-edit 2>&1 | Out-Null
    Write-Host ('   [第 1 步] 提交邮箱已设置为 : ' + $email) -ForegroundColor Green
} else {
    Write-Host '   [第 1 步] 未填写邮箱，提交邮箱保持原样。' -ForegroundColor Yellow
}

if ($DryRun) {
    Write-Host ''
    Write-Host '   [试运行] 已停在推送之前，未做任何 GitHub 操作。' -ForegroundColor Yellow
    Write-Host ('   本地待提交 : ' + ((git status --porcelain | Measure-Object).Count) + ' 处改动')
    Write-Host ('   本地分支   : ' + (git branch --show-current))
    exit 0
}

# ---- 检查 gh 是否安装、是否已登录 ----
if (-not (Get-Command gh -ErrorAction SilentlyContinue)) {
    Write-Host '[错误] 没有安装 GitHub 命令行工具。请运行：winget install --id GitHub.cli' -ForegroundColor Red
    exit 1
}
gh auth status 2>&1 | Out-Null
if ($LASTEXITCODE -ne 0) {
    Write-Host '[错误] 尚未登录 GitHub，请双击「推送到GitHub.bat」重新运行。' -ForegroundColor Red
    exit 1
}

$login = (gh api user -q .login 2>$null)
Write-Host ('   [第 2 步] GitHub 账号 : ' + $login) -ForegroundColor Green

# ---- 创建（或复用）公开仓库并推送 ----
$hasOrigin = @(git remote) -contains 'origin'
$exit = 0

if ($hasOrigin) {
    Write-Host '   [第 3 步] 已存在远程仓库 origin，直接推送...' -ForegroundColor Cyan
    git push -u origin main
    $exit = $LASTEXITCODE
} else {
    gh repo view $repoName --json name 2>$null | Out-Null
    if ($LASTEXITCODE -eq 0) {
        Write-Host '   [第 3 步] GitHub 上已有同名仓库，连接并推送...' -ForegroundColor Cyan
        git remote add origin ('https://github.com/' + $login + '/' + $repoName)
        git push -u origin main
        $exit = $LASTEXITCODE
    } else {
        Write-Host '   [第 3 步] 正在创建公开仓库并推送...' -ForegroundColor Cyan
        gh repo create $repoName --public --source=. --remote=origin --push
        $exit = $LASTEXITCODE
    }
}

if ($exit -eq 0) {
    $url = (gh repo view $repoName --json url -q .url 2>$null)
    if (-not $url) { $url = (git remote get-url origin 2>$null) }
    Write-Host ''
    Write-Host '  ============================================================' -ForegroundColor Green
    Write-Host '   成功：公开仓库已创建并推送完成' -ForegroundColor Green
    Write-Host '  ============================================================' -ForegroundColor Green
    Write-Host ('   公开网址 : ' + $url) -ForegroundColor Yellow
    Write-Host '  ============================================================' -ForegroundColor Green
    Write-Host '   下一步：用浏览器打开上面的网址，登录后即可看到你的作品集。' -ForegroundColor Green
} else {
    Write-Host ''
    Write-Host '  [错误] 推送失败，请阅读上方的提示信息。' -ForegroundColor Red
    Write-Host '         如果中文仓库名不被接受，可用纯英文名重试：' -ForegroundColor DarkYellow
    Write-Host '         gh repo create human-ai-collab-lab --public --source=. --remote=origin --push' -ForegroundColor DarkYellow
}

exit $exit
