# 项目介绍

本项目基于开源的 monolith 大规模实时推荐系统框架，聚焦其核心组件 Embedding Lookup 模块。该模块负责从大规模稀疏哈希表中高效检索嵌入向量，是在线推理阶段的关键性能瓶颈。为推动 monolith 在鲲鹏 ARM 架构平台上的迁移与落地，本项目在确保功能正确性的前提下，对原生代码进行深度适配与性能优化。通过充分挖掘鲲鹏 ARM 硬件特性，结合编译器编译选项优化、自旋锁调优、内存对齐优化以及 ARM SIMD 向量化改造等多项技术手段，显著降低 Embedding Lookup 模块的查表延迟，最终实现 ARM 平台上的高性能推理能力，为 monolith 推荐系统框架迁移至 ARM 架构提供坚实支撑。

# 环境部署
## 已验证环境
| 算法     | 包类型   | 操作系统                                      | CPU 类型             | 内存         | 编译器       | 其他           |
|----------|----------|-----------------------------------------------|----------------------|--------------|--------------|----------------|
| monolith | 源码包   | debian12 5.15 | Kunpeng 950 7592C    | 24 × 64 GB   | clang-16.0.6 | bazel-3.4.0    |
## 源码编译
1. 获取开源代码，假设安装路径为`/path/to`。
```bash
cd /path/to
git clone https://github.com/bytedance/monolith
```
2. 下载 monolith 的patch文件，假设安装路径为`/path/to`。
```bash
git clone https://gitcode.com/boostkit/monolith k_monolith
```
3. 应用patch。
```bash
cd monolith
patch -p1 < ../k_monolith/0001-boostsra-monolith.patch
```
4. 安装 bazel-3.4.0.
首先安装java，以 debian 系统为例。
```bash
sudo apt update
sudo apt install -y build-essential openjdk-11-jdk python3 zip unzip curl git
```
确认java版本。
```bash
java -version
# 应显示 OpenJDK 11
```
下载bazel 3.4.0源码，假设安装路径为`/path/to`。
```bash
cd /path/to
git clone https://github.com/bazelbuild/bazel.git
cd bazel
git checkout 3.4.0
```
确保已安装所需工具：
```bash
sudo apt install -y pkg-config zip g++ zlib1g-dev
```
编译bazel：
```bash
env EXTRA_BAZEL_ARGS="--host_javabase=@local_jdk//:jdk" bash ./compile.sh
```
编译成功后，bazel会安装在`/path/to/bazel/output/bazel`。
重命名并移至 monolith 目录：
```bash
mv /path/to/bazel/output/bazel /path/to/monolith/bazel-3.4.0-linux-arm64
```

5. 安装 llvm16.06
llvm 官方为多个平台提供了预编译的二进制包，托管在 https://github.com/llvm/llvm-project/releases，打开发布页面，在Assets列表中找到`clang+llvm-16.0.6-aarch64-linux-gnu.tar.xz`并下载，假设安装目录为/path/to/usr。
```bash
cd /path/to/usr
wget https://github.com/llvm/llvm-project/releases/download/llvmorg-16.0.6/clang+llvm-16.0.6-aarch64-linux-gnu.tar.xz
tar -xf clang+llvm-16.0.6-aarch64-linux-gnu.tar.xz
mv clang+llvm-16.0.6-aarch64-linux-gnu llvm-16.0.6
```
添加到环境变量。
```bash
export PATH=/path/to/usr/llvm-16.0.6/bin:$PATH
```
验证安装：
```bash
clang --version
```
应输出类似：
```bash
clang version 16.0.6
Target: aarch64-unknown-linux-gnu
...
```
6. 安装鲲鹏高性能优化库。
按照[鲲鹏社区提供的教程](https://www.hikunpeng.com/document/detail/zh/kunpengaccel/system-lib/dg-avx2ki/kunpengaccel_ksl_16_0004.html)进行安装。
本项目依赖kqmalloc和kpglibc两个优化库，假设它们已被安装在`/usr/local/ksl/lib`目录下。
> 注意：安装前请校验软件包完整性，并阅读《鲲鹏应用使能套件 BoostKit 用户许可协议 2.0》。

7. 编译源码。假设源码存放于`/path/to/monolith`目录下。
在本目录下创建一个脚本，写入以下内容：
```shell
#!/usr/bin/env bash
export CC=clang-16
export CXX=clang++-16
KQMALLOC_USE_THP=-1 LD_PRELOAD=/usr/local/ksl/lib/libkqmalloc.so:/usr/local/ksl/lib/libkpglibc.so numactl -C 288-335 -m 6 ./bazel-3.4.0-linux-arm64 run //monolith/native_training/runtime/hash_table:hash_table_benchmark
```
保存并退出后，`chmod +x test.sh`添加执行权限，执行`sh test.sh`进行编译并运行。
> 说明：编译选项说明：
> + `KQMALLOC_USE_THP`代表：由系统控制透明大页（THP）是否启用。
> + `LD_PRELOAD`代表：预加载鲲鹏优化库以替换默认内存管理和 glibc 行为。
> + `numactl -C 288-335 -m 6`代表：绑定到指定 NUMA 节点和 CPU 核心，单numa执行。

# 快速上手
## 性能测试
执行以下命令启动 Embedding Lookup 性能基准测试：
```bash
cd /path/to/monolith
sh test.sh
```
终端将输出不同线程数（1/4/8/12/16/32）下的查表延迟（latency），用于评估优化效果。

## 性能参考
| 线程数 | 9654时延(ms) | 920G基线(ms) | 920G使能所有优化点(ms) |
| ------ | ------------ | ------------ | ---------------------- |
| 1      | 37774.28     | 54105.96     | 29147.35               |
| 4      | 9941.69      | 16323.18     | 7516.06                |
| 8      | 4982.29      | 8713.80      | 3825.00                |
| 12     | 3367.91      | 5880.74      | 2744.16                |
| 16     | 2671.50      | 4553.01      | 2093.19                |
| 32     | 2073.21      | 2493.42      | 1673.37                |

950上平均时延自提升 49.41%，达成 1.27倍Zen4 9654性能。

## 单元测试（UT）
验证功能正确性及环境配置是否正常：
```bash
cd /path/to/monolith
bazel-3.4.0-linux-arm64 run //monolith/native_training/runtime/hash_table/cuckoohash:cuckoo_embedding_hash_table_test
```

# 贡献指南
如果使用过程中有任何问题，或者需要反馈特性需求和bug报告，可以提交issues联系我们，具体贡献方法可参考[这里](https://gitcode.com/boostkit/community/blob/master/docs/contributor/contributing.md)。

# 免责声明
此代码仓计划参与monolith开源组件，仅作monolith适配ARM平台，编码风格遵照原生开源软件，继承原生开源软件安全设计，不破坏原生开源软件设计及编码风格和方式，软件的任何漏洞与安全问题，均由相应的上游社区根据其漏洞和安全响应机制解决。请密切关注上游社区发布的通知和版本更新。鲲鹏计算社区对软件的漏洞及安全问题不承担任何责任。

# 许可证书
monolith 采用Apache 2.0 License许可证授权，支持修改代码和再开源。