# 编译指南<a name="ZH-CN_TOPIC_0000002535871239"></a>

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
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.2.3.1.2 "><p id="p1989317119359"><a name="p1989317119359"></a><a name="p1989317119359"></a>monolith</p>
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

monolith源码编译的详细操作步骤如下：

1. 获取monolith开源代码。假设安装路径为“/path/to“。

    ```bash
    cd /path/to
    git clone https://github.com/bytedance/monolith
    ```

2. 下载并应用Patch。

    ```bash
    git clone https://gitcode.com/boostkit/monolith k_monolith
    cd monolith
    patch -p1 < ../k_monolith/0001-boostsra-monolith.patch
    ```

3. 安装Bazel 3.4.0。

    1. 下载Bazel 3.4.0可执行文件。

        ```bash
        cd /path/to
        wget https://github.com/bazelbuild/bazel/releases/download/3.4.0/bazel-3.4.0-linux-arm64
        ```

    2. 将下载好的Bazel移至monolith目录：

        ```bash
        cp /path/to/bazel-3.4.0-linux-arm64 /path/to/monolith/bazel-3.4.0-linux-arm64
        ```

4. 安装LLVM 16.0.6。

    1. 假设安装目录为“/path/to/usr“，下载并安装：

        ```bash
        cd /path/to/usr
        wget https://github.com/llvm/llvm-project/releases/download/llvmorg-16.0.6/clang+llvm-16.0.6-aarch64-linux-gnu.tar.xz
        tar -xf clang+llvm-16.0.6-aarch64-linux-gnu.tar.xz
        mv clang+llvm-16.0.6-aarch64-linux-gnu llvm-16.0.6
        ```

        >![](public_sys-resources/icon-note.gif) **说明：** 
        >LLVM官方在GitHub的[release](https://github.com/llvm/llvm-project/releases)页面提供了多个平台的预编译二进制包。你也可以进入该页面，找到**clang+llvm-16.0.6-aarch64-linux-gnu.tar.xz**文件并下载。

    2. 添加到环境变量。

        ```bash
        export PATH=/path/to/usr/llvm-16.0.6/bin:$PATH
        ```

    3. 验证安装。

        ```bash
        clang --version
        ```

        预期结果：

        ```bash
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

    ```bash
    apt install python3 python3-pip python3-venv
    cd /path/to
    python -m venv emb
    source emb/bin/activate
    pip install numpy
    ```

    后续执行时，都要确认已激活安装numpy的python环境。

7. 编译源码。

    假设源码存放于“/path/to/monolith“目录下，在本目录下创建一个脚本，命名为test.sh，并写入以下内容：

    ```bash
    export CC=clang-16
    export CXX=clang++-16
    KQMALLOC_USE_THP=-1 LD_PRELOAD=/usr/local/ksl/lib/libkqmalloc.so:/usr/local/ksl/lib/libkpglibc.so numactl -C 288-335 -m 6 ./bazel-3.4.0-linux-arm64 run --copt=-DENABLE_KP //monolith/native_training/runtime/hash_table:hash_table_benchmark
    ```

    保存并退出后，首先为test.sh脚本添加可执行权限：

    ```bash
    chmod +x test.sh
    ```

    确保已将LLVM 16.0.6添加到环境变量后，执行test.sh脚本以编译并运行Embedding\_Lookup性能测试：

    ```bash
    sh test.sh
    ```

    >![](public_sys-resources/icon-note.gif) **说明：** 
    >
    >- KQMALLOC\_USE\_THP：表示由系统控制透明大页（THP）是否启用。
    >- LD\_PRELOAD：表示预加载鲲鹏优化库以替换默认内存管理和glibc行为。
    >- numactl -C 288-335 -m 6：表示绑定到指定NUMA节点和CPU核心，单NUMA执行。

    编译过程中，使用较高版本的 GCC或Clang（如 GCC 12 及以上）编译时，可能会出现如下错误：

    ```bash
    ERROR: /root/.cache/bazel/_bazel_root/xxxx/external/com_github_google_benchmark/BUILD.bazel:11:11: C++ compilation of rule "@com_github_google benchmark//:benchmark' failed (Exit 1)
    In file included from external/com_github_google_benchmark/src/benchmark_register.cc:15:
    external/com_github_google_benchmark/src/benchmark_register.h:22:30: error: no member named 'numeric_limits' in namespace 'std'
    ```

    原因：新版 GCC或Clang 对 C++ 标准库头文件的依赖更加严格，某些符号（如 std::numeric\_limits）必须显式包含对应头文件 <limits\> 才能使用。

    在报错提示的源文件中手动添加 \#include <limits\>。例如，若错误发生在以下文件：

    ```bash
    /root/.cache/bazel/_bazel_root/774c0a1e2be21d5e7cacc54e76797631/external/com_github_google_benchmark/src/benchmark_register.h 
    ```

    编辑该文件，在其头部（通常在其他标准头文件之后）加入：\#include <limits\>。保存后重新执行编译命令即可。
