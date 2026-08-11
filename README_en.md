# Introduction to Monolith

## Latest Updates

[2026.06.30]: Adapted and optimized the  open-source Monolith project for the Kunpeng Arm platform.

## Project Introduction

Based on the open-source Monolith large-scale real-time recommendation system framework, this project focuses on its core component, the Embedding Lookup module. This module is responsible for efficiently retrieving embedding vectors from large-scale sparse hash tables, which serves as a key performance bottleneck during the online inference phase. To accelerate the migration and deployment of Monolith on the Kunpeng Arm architecture platform, this project performs deep adaptation and performance optimization on the native code while ensuring strict functional correctness. By fully leveraging the hardware capabilities of the Kunpeng Arm platform, the project introduces multiple optimizations including compiler option tuning, spinlock optimization, memory alignment adjustment, and Arm SIMD vectorization. These enhancements significantly reduce the table lookup latency of the Embedding Lookup module, delivering high-performance inference capabilities on the Arm platform. They can provide a solid foundation for migrating the Monolith recommendation framework to the Arm architecture.

## Directory Structure

The directory structure of the open-source Monolith repository is as follows:

```text
monolith
├─ docs
|  ├─ en
|    ├─ installation_guide.md           // Installation guide
|    ├─ quick_start.md                  // Quick Start
|    └─ LICENSE                         // License file                               
├─ 0001-boostsra-monolith.patch         // Optimization patch
└─ README_en.md                         // Code repository introduction
```

## Documents

<a name="table1191773710200"></a>
<table><thead align="left"><tr id="row1291816372202"><th class="cellrowborder" valign="top" width="9.780978097809781%" id="mcps1.1.4.1.1"><p id="p291823714205"><a name="p291823714205"></a><a name="p291823714205"></a>Resource Type</p>
</th>
<th class="cellrowborder" valign="top" width="17.64176417641764%" id="mcps1.1.4.1.2"><p id="p13918183762016"><a name="p13918183762016"></a><a name="p13918183762016"></a>Resource Name</p>
</th>
Introduction to <th class="cellrowborder" valign="top" width="72.57725772577258%" id="mcps1.1.4.1.3"><p id="p89181437152019"><a name="p89181437152019"></a><a name="p89181437152019"></a>Resource Description</p>
</th>
</tr>
</thead>
<tbody><tr id="row939116371143"><td class="cellrowborder" valign="top" width="9.780978097809781%" headers="mcps1.1.4.1.1 "><p id="p1039163711413"><a name="p1039163711413"></a><a name="p1039163711413"></a>Document</p>
</td>
<td class="cellrowborder" valign="top" width="17.64176417641764%" headers="mcps1.1.4.1.2 "><p id="p03913372046"><a name="p03913372046"></a><a name="p03913372046"></a><a href="docs/en/quick_start.md">Quick Start</a></p>
</td>
<td class="cellrowborder" valign="top" width="72.57725772577258%" headers="mcps1.1.4.1.3 "><p id="p1139217371746"><a name="p1139217371746"></a><a name="p1139217371746"></a>Provides guidance for getting started with Monolith.</p>
</td>
</tr>
<tr id="row2918153732017"><td class="cellrowborder" valign="top" width="9.780978097809781%" headers="mcps1.1.4.1.1 "><p id="p598512211214"><a name="p598512211214"></a><a name="p598512211214"></a>Document</p>
</td>
<td class="cellrowborder" valign="top" width="17.64176417641764%" headers="mcps1.1.4.1.2 "><p id="p17918337172020"><a name="p17918337172020"></a><a name="p17918337172020"></a><a href="docs/en/installation_guide.md"> Installation Guide</a></p>
</td>
<td class="cellrowborder" valign="top" width="72.57725772577258%" headers="mcps1.1.4.1.3 "><p id="p15918183742018"><a name="p15918183742018"></a><a name="p15918183742018"></a>Provides guidance for compiling and installing Monolith.</p>
</td>
</tr>
</tbody>
</table>

## Disclaimer

This code repository contributes to the Monolith open-source component, and is used exclusively for Monolith Arm platform adaptation. It strictly adheres to the coding style and methods, as well as security design of the native open-source software. Any vulnerability and security issues of the software shall be resolved by the corresponding upstream communities according to their response mechanisms. Please pay attention to the notifications and version updates released by the upstream communities. The Kunpeng computing community does not assume any responsibility for software vulnerabilities and security issues.

## Contributions

We welcome your contributions to the community. If you have any questions/suggestions or want to provide feedback on feature requirements and bug reports, you can submit issues. For details, see the [contribution guideline](https://gitcode.com/boostkit/community/blob/master/docs/contributor/contributing.md). You are also welcome to share insights in the [Discussions](https://gitcode.com/boostkit/community/discussions). Thank you for your support.

## License

This project is released under the Apache License 2.0. For details, see [LICENSE](docs/en/LICENSE).

The documents of this project are licensed under CC-BY 4.0. For details, see [License](docs/en/LICENSE).
