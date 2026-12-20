# fxCG50-Development

CASIO fx-CG50向けネイティブアプリケーションの
開発・実機検証プロジェクト。

## Development Environment

- WSL2 / Ubuntu 26.04.1 LTS
- GiteaPC 1.1
- fxSDK 2.11.0
- GNU Binutils 2.42
- GCC 14.1.0 (SuperH)
- gint 2.11.0
- fxlibc 1.5.1
- libprof 2.4.0
- CMake

## Projects

| Project | Purpose |
|---|---|
| NativeProbe | Native C execution |
| CppProbe | C++ runtime and STL |
| FileTest | File read verification |
| FileWrite | File write verification |
| PerformanceProbe | Benchmark and CSV logging |

## Build

各プロジェクトのディレクトリで以下を実行する。

    fxsdk build-cg

## Dependencies

PerformanceProbeはlibprof 2.4.0を使用する。

fxSDK開発環境とlibprofのローカルGitリポジトリを
用意した状態で、リポジトリルートから以下を実行する。

    ./Scripts/PrepareLibProf.sh

固定リビジョンからlibprofをビルドし、
必要なファイルをPerformanceProbe/vendor/libprof/に配置する。

詳細な開発環境情報はDocuments/BuildEnvironment.mdを参照。

## Verification

実機検証結果をVerificationディレクトリで管理する。
