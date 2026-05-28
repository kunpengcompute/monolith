# Installation Guide

## Verified Environments

**Table 1** Verified environment

<a name="table15556133111213"></a>

<table><thead align="left"><tr id="row18557031172112"><th class="cellrowborder" valign="top" width="30%" id="mcps1.2.3.1.1"><p id="p16557331132113"><a name="p16557331132113"></a><a name="p16557331132113"></a>Item</p>
</th>
<th class="cellrowborder" valign="top" width="70%" id="mcps1.2.3.1.2"><p id="p1455723114217"><a name="p1455723114217"></a><a name="p1455723114217"></a>Description</p>
</th>
</tr>
</thead>
<tbody><tr id="row144833414330"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.3.1.1 "><p id="p64814345332"><a name="p64814345332"></a><a name="p64814345332"></a>OS</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.2.3.1.2 "><p id="p1248134123311"><a name="p1248134123311"></a><a name="p1248134123311"></a>Debian12 5.15</p>
</td>
</tr>
<tr id="row3491334133320"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.3.1.1 "><p id="p349334163310"><a name="p349334163310"></a><a name="p349334163310"></a>CPU</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.2.3.1.2 "><p id="p1781018616189"><a name="p1781018616189"></a><a name="p1781018616189"></a>New Kunpeng 920 processor model</p>
</td>
</tr>
<tr id="row06759372337"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.3.1.1 "><p id="p136754373331"><a name="p136754373331"></a><a name="p136754373331"></a>Memory</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.2.3.1.2 "><p id="p836582411359"><a name="p836582411359"></a><a name="p836582411359"></a>16 × 64 GB</p>
</td>
</tr>
<tr id="row16675437133319"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.3.1.1 "><p id="p11676193715331"><a name="p11676193715331"></a><a name="p11676193715331"></a>Compiler</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.2.3.1.2 "><p id="p11752627183513"><a name="p11752627183513"></a><a name="p11752627183513"></a>Clang 16.0.6</p>
</td>
</tr>
<tr id="row9155154293316"><td class="cellrowborder" valign="top" width="30%" headers="mcps1.2.3.1.1 "><p id="p10155442113315"><a name="p10155442113315"></a><a name="p10155442113315"></a>Other</p>
</td>
<td class="cellrowborder" valign="top" width="70%" headers="mcps1.2.3.1.2 "><p id="p31551942193311"><a name="p31551942193311"></a><a name="p31551942193311"></a>Bazel 3.4.0<span id="ph732773071916"><a name="ph732773071916"></a><a name="ph732773071916"></a> or Python 3.10.18</span></p>
</td>
</tr>
</tbody>
</table>

## Source Code Compilation


1. Obtain the monolith open-source code. Assume that the installation path is `/path/to`.

    ```bash
    cd /path/to
    git clone https://github.com/bytedance/monolith
    ```

2. Download and apply the patch.

    ```bash
    git clone https://gitcode.com/boostkit/monolith k_monolith
    cd monolith
    patch -p1 < ../k_monolith/0001-boostsra-monolith.patch
    ```

3. Install Bazel 3.4.0.

    1. Download the Bazel 3.4.0 executable file.

        ```bash
        cd /path/to
        wget https://github.com/bazelbuild/bazel/releases/download/3.4.0/bazel-3.4.0-linux-arm64
        ```

    2. Move the downloaded Bazel to the `monolith` directory.

        ```bash
        cp /path/to/bazel-3.4.0-linux-arm64 /path/to/monolith/bazel-3.4.0-linux-arm64
        ```

4. Install LLVM 16.0.6.

    1. Assume that the installation directory is `/path/to/usr`. Download and install LLVM 16.0.6.

        ```bash
        cd /path/to/usr
        wget https://github.com/llvm/llvm-project/releases/download/llvmorg-16.0.6/clang+llvm-16.0.6-aarch64-linux-gnu.tar.xz
        tar -xf clang+llvm-16.0.6-aarch64-linux-gnu.tar.xz
        mv clang+llvm-16.0.6-aarch64-linux-gnu llvm-16.0.6
        ```

        >![note](public_sys-resources/icon-note.gif) **NOTE**
        >LLVM provides precompiled binary packages for multiple platforms on the GitHub [release](https://github.com/llvm/llvm-project/releases) page. You can also go to this page, find the `clang+llvm-16.0.6-aarch64-linux-gnu.tar.xz` file, and download it.

    2. Configure the environment variable.

        ```bash
        export PATH=/path/to/usr/llvm-16.0.6/bin:$PATH
        ```

    3. Verify the installation.

        ```bash
        clang --version
        ```

        The expected result is as follows:

        ```bash
        clang version 16.0.6
        Target: aarch64-unknown-linux-gnu
        ...
        ```

5. Install the Kunpeng System Library (KSL).

    For openEuler, follow the instructions provided by the [Kunpeng community](https://www.hikunpeng.com/document/detail/en/kunpengaccel/system-lib/dg-avx2ki/kunpengaccel_ksl_16_0003.html). For Debian, you need to submit an issue to contact the support personnel. This project depends on the KQMalloc and kpglibc system libraries. Assume that they have been installed in the `/usr/local/ksl/lib` directory.

    >![notice](public_sys-resources/icon-notice.gif) **NOTICE**
    >Before the installation, verify the software package integrity and read the _Kunpeng BoostKit User License Agreement 2.0_.

6. Install Python and NumPy

    Assume that the Python environment is installed in the `/path/to` directory. Run the following commands to create a Python virtual environment and install the NumPy library:

    ```bash
    apt install python3 python3-pip python3-venv
    cd /path/to
    python -m venv emb
    source emb/bin/activate
    pip install numpy
    ```

    During subsequent execution, ensure that the Python environment where NumPy is installed has been activated.

7. Compile the source code.

    Assume that the source code is stored in the `/path/to/monolith` directory. Create a script named `test.sh` in this directory and write the following content into the script:

    ```bash
    export CC=clang-16
    export CXX=clang++-16
    KQMALLOC_USE_THP=-1 LD_PRELOAD=/usr/local/ksl/lib/libkqmalloc.so:/usr/local/ksl/lib/libkpglibc.so numactl -C 288-335 -m 6 ./bazel-3.4.0-linux-arm64 run --copt=-DENABLE_KP //monolith/native_training/runtime/hash_table:hash_table_benchmark
    ```

    Save the file and exit. Then, grant the execute permission to the `test.sh` script.

    ```bash
    chmod +x test.sh
    ```

    Ensure that LLVM 16.0.6 has been added to the environment variable, and then run the `test.sh` script to compile and execute the Embedding\_Lookup performance test.'

    ```bash
    sh test.sh
    ```

    >![note](public_sys-resources/icon-note.gif) **NOTE**
    >
    >- `KQMALLOC_USE_THP`: specifies whether the system controls the enablement of Transparent Huge Pages (THP).
    >- `LD_PRELOAD`: preloads the Kunpeng optimization library to override the default memory management and glibc functions.
    >- `numactl -C 288-335 -m 6`: binds the execution to the specified CPU cores and NUMA node, enforcing single-NUMA execution.

    During the compilation, if GCC or Clang of a later version (for example, GCC 12 or later) is used, the following error may occur:

    ```bash
    ERROR: /root/.cache/bazel/_bazel_root/xxxx/external/com_github_google_benchmark/BUILD.bazel:11:11: C++ compilation of rule "@com_github_google benchmark//:benchmark' failed (Exit 1)
    In file included from external/com_github_google_benchmark/src/benchmark_register.cc:15:
    external/com_github_google_benchmark/src/benchmark_register.h:22:30: error: no member named 'numeric_limits' in namespace 'std'
    ```

    Cause: The new GCC or Clang version has stricter dependency checks on C++ standard library header files. Certain symbols (such as `std::numeric_limits`) require the explicit inclusion of the header file before they can be used.

    Manually add \#include <limits\> to the source file where the error is reported. For example, if the error occurs in the following file:

    ```bash
    /root/.cache/bazel/_bazel_root/774c0a1e2be21d5e7cacc54e76797631/external/com_github_google_benchmark/src/benchmark_register.h 
    ```

    Edit the file and add \#include <limits\> at the top of the file (usually after other standard header files). Save the file and re-run the compile command.
