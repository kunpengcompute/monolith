# Monolith项目介绍

简体中文|[English](./README_en.md)

本文档介绍Monolith大规模实时推荐系统在鲲鹏ARM平台的适配与优化项目，聚焦其核心组件Embedding Lookup模块的性能调优与深度适配。

## 最新消息

[2026-06-30]：基于开源的Monolith进行鲲鹏ARM平台的适配与优化。对应的鲲鹏BoostKit产品版本号是：26.1.RC1。

## 项目简介

本项目基于开源的Monolith大规模实时推荐系统框架，聚焦其核心组件Embedding Lookup模块。该模块负责从大规模稀疏哈希表中高效检索嵌入向量，是在线推理阶段的关键性能瓶颈。为推动Monolith在鲲鹏ARM架构平台上的迁移与落地，本项目在确保功能正确性的前提下，对原生代码进行深度适配与性能优化。通过充分挖掘鲲鹏ARM硬件特性，结合编译器编译选项优化、自旋锁调优、内存对齐优化以及ARM SIMD向量化改造等多项技术手段，显著降低Embedding Lookup模块的查表延迟，最终实现ARM平台上的高性能推理能力，为Monolith推荐系统框架迁移至ARM架构提供坚实支撑。

## 目录结构

Monolith开源仓项目目录层级介绍如下：

```text
monolith
├─ docs
|  ├─ zh
|     ├─ installation_guide.md           // 安装指南
|     ├─ quick_start.md                  // 快速入门
|     ├─ release_notes.md                // 版本说明书
|     └─ LICENSE                         // LICENSE文件                                
├─ 0001-boostsra-monolith.patch          // 优化patch
└─ README.md                             // 代码仓介绍
```

## 学习文档

| 学习文档名称 | 学习文档简介 |
| --- | --- |
| 《[快速入门](docs/zh/quick_start.md)》 | 提供Monolith快速入门指导。 |
| 《[安装指南](docs/zh/installation_guide.md)》 | 提供Monolith编译安装方法指导。 |
| 《[版本说明书](docs/zh/release_notes.md)》 | 提供Monolith版本说明。 |

## 免责声明

此代码仓计划参与Monolith开源组件，仅作Monolith适配ARM平台，编码风格遵照开源软件，继承开源软件安全设计，不破坏开源软件设计及编码风格和方式，软件的任何漏洞与安全问题，均由相应的上游社区根据其漏洞和安全响应机制解决。请密切关注上游社区发布的通知和版本更新。鲲鹏计算社区对软件的漏洞及安全问题不承担任何责任。

## License

- 本项目采用MIT许可证授权，详见[LICENSE](LICENSE)文件。

- 本项目的文档适用CC-BY 4.0许可证，具体请参见文件[LICENSE](docs/zh/LICENSE)文件。

## 贡献声明

欢迎大家为社区做贡献，如果使用过程中有任何问题/建议，或者需要反馈特性需求和bug报告，可以提交[Issues](https://gitcode.com/boostkit/community/blob/master/docs/contributor/issue-submit.md)联系我们，具体贡献方法可参考[贡献指南](https://gitcode.com/boostkit/community/blob/master/docs/contributor/contributing.md)。同时也欢迎大家在[讨论专区](https://gitcode.com/boostkit/community/discussions)展开讨论交流。感谢您的支持。

## 致谢

感谢来自社区的每一个PR，欢迎贡献Monolith！
