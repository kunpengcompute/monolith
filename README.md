# monolith项目介绍<a name="ZH-CN_TOPIC_0000002504051590"></a>

## 最新消息<a name="ZH-CN_TOPIC_0000002518656634"></a>

- \[2026.3.30\]：基于ByteDance开源的monolith进行鲲鹏ARM平台的适配与优化。

## 项目简介<a name="ZH-CN_TOPIC_0000002518496712"></a>

本项目基于开源的monolith大规模实时推荐系统框架，聚焦其核心组件Embedding Lookup模块。该模块负责从大规模稀疏哈希表中高效检索嵌入向量，是在线推理阶段的关键性能瓶颈。为推动monolith在鲲鹏ARM架构平台上的迁移与落地，本项目在确保功能正确性的前提下，对原生代码进行深度适配与性能优化。通过充分挖掘鲲鹏ARM硬件特性，结合编译器编译选项优化、自旋锁调优、内存对齐优化以及ARM SIMD向量化改造等多项技术手段，显著降低Embedding Lookup模块的查表延迟，最终实现ARM平台上的高性能推理能力，为monolith推荐系统框架迁移至ARM架构提供坚实支撑。

## 目录结构<a name="ZH-CN_TOPIC_0000002550096477"></a>

monolith开源仓项目目录层级介绍如下：

```text
monolith
├─ docs
|  ├─ zh
|  |  └─ LICENSE                         // LICENSE文件
|  └─ *.md                               // 文档
├─ 0001-boostsra-monolith.patch          // 优化patch
└─ README.md                             // README
```

## 学习文档<a name="ZH-CN_TOPIC_0000002518656632"></a>

<a name="table1191773710200"></a>
<table><thead align="left"><tr id="row1291816372202"><th class="cellrowborder" valign="top" width="9.780978097809781%" id="mcps1.1.4.1.1"><p id="p291823714205"><a name="p291823714205"></a><a name="p291823714205"></a>学习资源类别</p>
</th>
<th class="cellrowborder" valign="top" width="17.64176417641764%" id="mcps1.1.4.1.2"><p id="p13918183762016"><a name="p13918183762016"></a><a name="p13918183762016"></a>学习资源名称</p>
</th>
<th class="cellrowborder" valign="top" width="72.57725772577258%" id="mcps1.1.4.1.3"><p id="p89181437152019"><a name="p89181437152019"></a><a name="p89181437152019"></a>学习资源简介</p>
</th>
</tr>
</thead>
<tbody><tr id="row939116371143"><td class="cellrowborder" valign="top" width="9.780978097809781%" headers="mcps1.1.4.1.1 "><p id="p1039163711413"><a name="p1039163711413"></a><a name="p1039163711413"></a>文档</p>
</td>
<td class="cellrowborder" valign="top" width="17.64176417641764%" headers="mcps1.1.4.1.2 "><p id="p03913372046"><a name="p03913372046"></a><a name="p03913372046"></a><a href="docs/quick_start.md">快速入门</a></p>
</td>
<td class="cellrowborder" valign="top" width="72.57725772577258%" headers="mcps1.1.4.1.3 "><p id="p1139217371746"><a name="p1139217371746"></a><a name="p1139217371746"></a>提供<span>monolith</span>快速入门指导。</p>
</td>
</tr>
<tr id="row2918153732017"><td class="cellrowborder" valign="top" width="9.780978097809781%" headers="mcps1.1.4.1.1 "><p id="p598512211214"><a name="p598512211214"></a><a name="p598512211214"></a>文档</p>
</td>
<td class="cellrowborder" valign="top" width="17.64176417641764%" headers="mcps1.1.4.1.2 "><p id="p17918337172020"><a name="p17918337172020"></a><a name="p17918337172020"></a><a href="docs/installation_guide.md">安装指南</a></p>
</td>
<td class="cellrowborder" valign="top" width="72.57725772577258%" headers="mcps1.1.4.1.3 "><p id="p15918183742018"><a name="p15918183742018"></a><a name="p15918183742018"></a>提供<span>monolith</span>编译安装方法指导。</p>
</td>
</tr>
</tbody>
</table>

# 免责声明<a name="ZH-CN_TOPIC_0000002504071266"></a>

此代码仓计划参与monolith开源组件，仅作monolith适配ARM平台，编码风格遵照原生开源软件，继承原生开源软件安全设计，不破坏原生开源软件设计及编码风格和方式，软件的任何漏洞与安全问题，均由相应的上游社区根据其漏洞和安全响应机制解决。请密切关注上游社区发布的通知和版本更新。鲲鹏计算社区对软件的漏洞及安全问题不承担任何责任。

# 贡献指南<a name="ZH-CN_TOPIC_0000002503911416"></a>

欢迎大家为社区做贡献，如果使用过程中有任何问题/建议，或者需要反馈特性需求和bug报告，可以提交Issues联系我们，具体贡献方法可参考[这里](https://gitcode.com/boostkit/community/blob/master/docs/contributor/contributing.md)。同时也欢迎大家在[讨论专区](https://gitcode.com/boostkit/community/discussions)展开讨论交流。感谢您的支持。

## License<a name="ZH-CN_TOPIC_0000002549976493"></a>

本项目的文档适用CC-BY 4.0许可证，具体请参见[LICENSE](docs/zh/LICENSE)文件。