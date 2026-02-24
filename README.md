# 项目介绍<a name="ZH-CN_TOPIC_0000002504051590"></a>

本项目基于开源的Monolith大规模实时推荐系统框架，聚焦其核心组件Embedding Lookup模块。该模块负责从大规模稀疏哈希表中高效检索嵌入向量，是在线推理阶段的关键性能瓶颈。为推动Monolith在鲲鹏ARM架构平台上的迁移与落地，本项目在确保功能正确性的前提下，对原生代码进行深度适配与性能优化。通过充分挖掘鲲鹏ARM硬件特性，结合编译器编译选项优化、自旋锁调优、内存对齐优化以及ARM SIMD向量化改造等多项技术手段，显著降低Embedding Lookup模块的查表延迟，最终实现ARM平台上的高性能推理能力，为Monolith推荐系统框架迁移至ARM架构提供坚实支撑。

# 版本说明<a name="ZH-CN_TOPIC_0000002537602071"></a>

本项目基于ByteDance开源的Monolith进行鲲鹏ARM平台的适配与优化。

# 环境部署<a name="ZH-CN_TOPIC_0000002535871239"></a>



## 已验证环境<a name="ZH-CN_TOPIC_0000002535872419"></a>

**表 1**  已验证环境

<a name="table15556133111213"></a>

<table><thead align="left"><tr id="row18557031172112"><th class="cellrowborder" valign="top" width="30%" id="mcps1.2.3.1.1"><p id="p16557331132113"><a name="p16557331132113"></a><a name="p16557331132113"></a>项目</p>
</th>
<th class="cellrowborder" valign="top" width="70%" id="mcps1.2.3.1.2"><p id="p1455723114217"><a name="p1455723114217"></a><a name="p1455723114217"></a>说明</p>
</th>
</tr>
</thead>
<tbody><tr id="row28931711153510"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.3.1.1 "><p id="p18893161193517"><a name="p18893161193517"></a><a name="p18893161193517"></a>算法</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.2.3.1.2 "><p id="p1989317119359"><a name="p1989317119359"></a><a name="p1989317119359"></a>Monolith</p>
</td>
</tr>
<tr id="row144833414330"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.3.1.1 "><p id="p64814345332"><a name="p64814345332"></a><a name="p64814345332"></a>操作系统</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.2.3.1.2 "><p id="p1248134123311"><a name="p1248134123311"></a><a name="p1248134123311"></a>Debian12 5.15</p>
</td>
</tr>
<tr id="row3491334133320"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.3.1.1 "><p id="p349334163310"><a name="p349334163310"></a><a name="p349334163310"></a>CPU</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.2.3.1.2 "><p id="p1781018616189"><a name="p1781018616189"></a><a name="p1781018616189"></a>鲲鹏920新型号处理器（7270Z/7280Z）</p>
</td>
</tr>
<tr id="row06759372337"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.3.1.1 "><p id="p136754373331"><a name="p136754373331"></a><a name="p136754373331"></a>内存</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.2.3.1.2 "><p id="p836582411359"><a name="p836582411359"></a><a name="p836582411359"></a>16 × 64GB</p>
</td>
</tr>
<tr id="row16675437133319"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.3.1.1 "><p id="p11676193715331"><a name="p11676193715331"></a><a name="p11676193715331"></a>编译器</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.2.3.1.2 "><p id="p11752627183513"><a name="p11752627183513"></a><a name="p11752627183513"></a>Clang 16.0.6</p>
</td>
</tr>
<tr id="row9155154293316"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.3.1.1 "><p id="p10155442113315"><a name="p10155442113315"></a><a name="p10155442113315"></a>其他</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.2.3.1.2 "><p id="p31551942193311"><a name="p31551942193311"></a><a name="p31551942193311"></a>Bazel 3.4.0<span id="ph732773071916"><a name="ph732773071916"></a><a name="ph732773071916"></a>；Python 3.10.18</span></p>
</td>
</tr>
</tbody>
</table>


## 源码编译<a name="ZH-CN_TOPIC_0000002503912602"></a>

Monolith源码编译的详细操作步骤如下：

1. 获取Monolith开源代码。假设安装路径为“/path/to“。

    ```
    cd /path/to
    git clone https://github.com/bytedance/monolith
    ```

2. 下载并应用Patch。

    ```
    git clone https://gitcode.com/boostkit/monolith k_monolith
    cd monolith
    patch -p1 < ../k_monolith/0001-boostsra-monolith.patch
    ```

3. 安装Bazel 3.4.0。

    1. 下载Bazel 3.4.0可执行文件。

        ```
        cd /path/to
        wget https://github.com/bazelbuild/bazel/releases/download/3.4.0/bazel-3.4.0-linux-arm64
        ```

    2. 将下载好的Bazel移至Monolith目录：

        ```
        cp /path/to/bazel-3.4.0-linux-arm64 /path/to/monolith/bazel-3.4.0-linux-arm64
        ```

4. 安装LLVM 16.0.6。

    1. 假设安装目录为“/path/to/usr“，下载并安装：

        ```
        cd /path/to/usr
        wget https://github.com/llvm/llvm-project/releases/download/llvmorg-16.0.6/clang+llvm-16.0.6-aarch64-linux-gnu.tar.xz
        tar -xf clang+llvm-16.0.6-aarch64-linux-gnu.tar.xz
        mv clang+llvm-16.0.6-aarch64-linux-gnu llvm-16.0.6
        ```

        >![](public_sys-resources/icon-note.gif) **说明：** 
        >LLVM官方在GitHub的[release](https://github.com/llvm/llvm-project/releases)页面提供了多个平台的预编译二进制包。你也可以进入该页面，找到**clang+llvm-16.0.6-aarch64-linux-gnu.tar.xz**文件并下载。

    2. 添加到环境变量。

        ```
        export PATH=/path/to/usr/llvm-16.0.6/bin:$PATH
        ```

    3. 验证安装。

        ```
        clang --version
        ```

        预期结果：

        ```
        clang version 16.0.6
        Target: aarch64-unknown-linux-gnu
        ...
        ```

5. 安装鲲鹏系统库。

    openEuler系统可以按照[鲲鹏社区](https://www.hikunpeng.com/document/detail/zh/kunpengaccel/system-lib/dg-avx2ki/kunpengaccel_ksl_16_0004.html)提供的教程进行安装。debian系统需要根据[KQMalloc](https://gitcode.com/boostkit/kqmalloc)和[kpglibc](https://gitcode.com/boostkit/kpglibc)开源代码仓的构建脚本进行构建。本项目依赖KQMalloc和kpglibc两个系统库，假设它们已被安装在“/usr/local/ksl/lib“目录下。

    >![](public_sys-resources/icon-notice.gif) **须知：** 
    >安装前请校验软件包完整性，并阅读《鲲鹏应用使能套件 BoostKit 用户许可协议 2.0》。

6. 安装python与numpy

    假设python环境安装在/path/to目录下。执行下列指令，即可创建python虚拟环境，并安装numpy库：

    ```
    apt install python3 python3-pip python3-venv
    cd /path/to
    python -m venv emb
    source emb/bin/activate
    pip install numpy
    ```

    后续执行时，都要确认已激活安装numpy的python环境。

7. 编译源码。

    假设源码存放于“/path/to/monolith“目录下，在本目录下创建一个脚本，命名为test.sh，并写入以下内容：

    ```
    export CC=clang-16
    export CXX=clang++-16
    KQMALLOC_USE_THP=-1 LD_PRELOAD=/usr/local/ksl/lib/libkqmalloc.so:/usr/local/ksl/lib/libkpglibc.so numactl -C 288-335 -m 6 ./bazel-3.4.0-linux-arm64 run --copt=-DENABLE_KP //monolith/native_training/runtime/hash_table:hash_table_benchmark
    ```

    保存并退出后，首先为test.sh脚本添加可执行权限：

    ```
    chmod +x test.sh
    ```

    确保已将LLVM 16.0.6添加到环境变量后，执行test.sh脚本以编译并运行Embedding\_Lookup性能测试：

    ```
    sh test.sh
    ```

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >
    >-   KQMALLOC\_USE\_THP：表示由系统控制透明大页（THP）是否启用。
    >-   LD\_PRELOAD：表示预加载鲲鹏优化库以替换默认内存管理和glibc行为。
    >-   numactl -C 288-335 -m 6：表示绑定到指定NUMA节点和CPU核心，单NUMA执行。

    编译过程中，使用较高版本的 GCC或Clang（如 GCC 12 及以上）编译时，可能会出现如下错误：

    ```
    ERROR: /root/.cache/bazel/_bazel_root/xxxx/external/com_github_google_benchmark/BUILD.bazel:11:11: C++ compilation of rule "@com_github_google benchmark//:benchmark' failed (Exit 1)
    In file included from external/com_github_google_benchmark/src/benchmark_register.cc:15:
    external/com_github_google_benchmark/src/benchmark_register.h:22:30: error: no member named 'numeric_limits' in namespace 'std'
    ```

    原因：新版 GCC或Clang 对 C++ 标准库头文件的依赖更加严格，某些符号（如 std::numeric\_limits）必须显式包含对应头文件 <limits\> 才能使用。

    在报错提示的源文件中手动添加 \#include <limits\>。例如，若错误发生在以下文件：

    ```
    /root/.cache/bazel/_bazel_root/774c0a1e2be21d5e7cacc54e76797631/external/com_github_google_benchmark/src/benchmark_register.h 
    ```

    编辑该文件，在其头部（通常在其他标准头文件之后）加入：\#include <limits\>。保存后重新执行编译命令即可。

# 快速上手<a name="ZH-CN_TOPIC_0000002535791207"></a>



## 性能测试<a name="ZH-CN_TOPIC_0000002535895943"></a>

执行以下命令启动Embedding Lookup性能基准测试：

```
cd /path/to/monolith 
sh test.sh
```

终端将输出不同线程数（1/4/8/12/16/32）下的查表延迟（latency），用于评估优化效果。

性能测试结果如下：
```
Target //monolith/native_training/runtime/hash_table:hash_table_benchmark up-to-date:
bazel-bin/monolith/native_training/runtime/hash_table/hash_table_benchmark
INFO: Elapsed time: 25.750s, Critical Path: 20.97s
INFO: 502 processes: 502 local.
INFO: Build completed successfully, 506 total actions
INFO: Build completed successfully, 506 total actions
2025-04-06 16:15:14
Running /root/.cache/bazel/_bazel_root/dbf0f40e374fbc5aa6cac176dcb94747/execroot/main/bazel-out/aarch64-opt/bin/monolith/native_training/runtime/hash_table/hash_table_benchmark
Run on (384 X 2600 MHz CPU s)
CPU Caches:
L1 Data 64K (x192)
L1 Instruction 128K (x192)
L2 Unified 1024K (x192)
L3 Unified 23296K (x24)
Load Average: 12.74, 41.51, 120.19
WARNING CPU scaling is enabled, the benchmark real time measurements may be noisy and will incur extra overhead.
WARNING: Logging before InitGoogleLogging() is written to STDERR
I0406 16:15:14.758088 419215 cuckoo_embedding_hash_table.cc:136] skip_zero_embedding: 0
Benchmark Time CPU Iterations
BM_Find/200000000/1/32 29205923557 ns 29205889200 ns 1
BM_Find/200000000/4/32 7452221632 ns 7451761660 ns 1
BM_Find/200000000/8/32 3865206003 ns 3864757590 ns 1
BM_Find/200000000/12/32 2643050194 ns 2643023170 ns 1
BM_Find/200000000/16/32 2075133562 ns 2075018770 ns 1
BM_Find/200000000/32/32 1806290150 ns 1805845290 ns 1
```

## 单元测试（UT）<a name="ZH-CN_TOPIC_0000002504255972"></a>

验证功能正确性及环境配置是否正常：

```
cd /path/to/monolith
./bazel-3.4.0-linux-arm64 run --copt=-DENABLE_KP //monolith/native_training/runtime/hash_table/cuckoohash:cuckoo_embedding_hash_table_test
```

功能测试结果如下：

```
......
[----------] 2 tests from SkipZeroEmbedding/EmbeddingHashTableSkipZeroEmbeddingTest
[ RUN      ] SkipZeroEmbedding/EmbeddingHashTableSkipZeroEmbeddingTest.AssignSkipZeroEmbedding/0 
[       OK ] SkipZeroEmbedding/EmbeddingHashTableSkipZeroEmbeddingTest.AssignSkipZeroEmbedding/0 (30 ms)

Global test environment tear-down
[==========] 30 tests from 5 test suites ran.(12212 ms	total)
[  PASSED  ] 30 tests.
```

# 贡献指南<a name="ZH-CN_TOPIC_0000002503911416"></a>

如果使用过程中有任何问题，或者需要反馈特性需求和bug报告，可以提交issues联系我们，具体贡献方法可参考[这里](https://gitcode.com/boostkit/community/blob/master/docs/contributor/contributing.md)。

# 免责声明<a name="ZH-CN_TOPIC_0000002504071266"></a>

此代码仓计划参与Monolith开源组件，仅作Monolith适配ARM平台，编码风格遵照原生开源软件，继承原生开源软件安全设计，不破坏原生开源软件设计及编码风格和方式，软件的任何漏洞与安全问题，均由相应的上游社区根据其漏洞和安全响应机制解决。请密切关注上游社区发布的通知和版本更新。鲲鹏计算社区对软件的漏洞及安全问题不承担任何责任。

# 许可证书<a name="ZH-CN_TOPIC_0000002535871243"></a>

本项目采用Apache 2.0 License许可证授权，支持修改代码和再开源。详见LICENSE文件。

参考链接：[monolith · BoostKit/monolith - AtomGit | GitCode](https://gitcode.com/boostkit/monolith/blob/master/LICENSE)。

