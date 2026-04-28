$ErrorActionPreference = "Stop"

$workspaceDoc = "D:\Code\Qt\NetTool\design.docx"
$outputDoc = "D:\Code\Qt\NetTool\05本科毕业设计（概要设计说明书）-已完成.docx"
$externalOutputDoc = "D:\Study\毕设\毕业设计过程文档（往年）\过程文档\05本科毕业设计（概要设计说明书）-已完成.docx"

$content = @'
H1|1 引言
H2|1.1 编写目的
P|概要设计说明书是在需求规格说明书基础上的进一步细化文档，用于说明“基于 C++ Qt 的网络测试工具”在软件结构、模块划分、界面组织、内部接口和异常处理等方面的总体设计方案。本文档重点回答系统如何实现、由哪些模块组成、模块之间如何协作以及关键数据如何流动等问题，为后续详细设计、编码实现、测试验收和毕业设计答辩提供统一依据。
P|本文档的主要读者包括指导教师、项目评审人员、程序开发人员、测试人员以及后续可能接手维护本系统的技术人员。
H2|1.2 背景
P|本系统名称为“基于 C++ Qt 的网络测试工具”。系统面向网络开发工程师、软件测试人员、物联网调试人员以及计算机相关专业学生，提供集网络抓包、协议解析、主动通信、遥测监测和可视化展示于一体的桌面端调试平台。
P|随着工业互联网、嵌入式设备通信和私有协议应用场景的增多，单一的抓包工具或单一的通信调试工具已难以满足实际调试需要。现有工具虽然在某一方面功能强大，但常常存在使用门槛高、功能分散、难以与自定义协议结合等问题。本系统通过 Qt 跨平台界面框架与 Npcap/Libpcap 底层抓包能力相结合，形成“被动监听 + 主动发送 + 规则分析 + 结果展示”的一体化解决方案。
H2|1.3 术语
P|Qt：跨平台 C++ 应用开发框架，提供图形界面、网络通信、事件循环、信号与槽、多线程等能力，是本系统的基础开发框架。
P|Npcap/Libpcap：用于底层数据包捕获的驱动或库。Windows 平台使用 Npcap，Linux 平台使用 Libpcap。
P|混杂模式：网卡的一种工作模式。开启后，网卡能够接收经过该网络介质的所有帧，而不仅仅是发往本机的帧。
P|TLV/定长包头协议：本系统在主动通信模块中设计的应用层报文组织方式，用于解决消息边界标识、文件分块传输和序列控制问题。
P|PacketInfo：系统内部用于承载一次抓包解析结果的核心结构体，保存时间戳、协议类型、源目地址、端口、摘要、原始数据等信息。
P|MonitorRule：数据监测模块中的规则结构体，用于描述帧标识、字节偏移、数据类型、位偏移、位长度以及数学换算流水线等配置。
H2|1.4 参考资料
P|（1）《本科毕业设计（论文）需求规格说明书》。
P|（2）Qt 6 官方开发文档。
P|（3）Npcap / Libpcap 官方接口文档。
P|（4）TCP/IP 协议族相关教材与课程资料。
P|（5）项目源代码目录：core、drivers、ui 等模块实现文件。
H1|2 总体设计
H2|2.1 系统体系结构
P|系统采用分层设计思想，自上而下划分为用户界面层、业务逻辑层和底层驱动与网络访问层三部分。各层职责清晰，通过 Qt 信号槽、抽象接口和数据结构进行交互，从而保证系统具有良好的可维护性和可扩展性。
P|用户界面层主要由 MainWindow、CaptureTaskForm、CommTaskForm、MonitorSettingsDialog、PacketDetailDialog、DeviceSelectDialog、NetConfigDialog 等界面组件构成，负责参数输入、任务切换、结果显示和交互控制。
P|业务逻辑层主要负责数据解析、通信封装、遥测计算、过滤展示等核心逻辑，典型类包括 PacketProcessor、MonitorRule 以及主动通信模块中的数据收发控制逻辑。
P|底层驱动与网络访问层主要负责网卡枚举、设备打开、数据抓取以及 TCP/UDP 网络连接建立等底层操作。系统通过 AbstractSniffer 定义统一抓包接口，再由 WinSniffer 和 LinuxSniffer 提供不同平台下的具体实现，并通过 SnifferFactory 完成实例创建。
H2|2.2 系统总体功能结构
P|从功能上看，系统由数据捕获模块、数据解析模块、主动通信模块、数据监测模块和数据展示模块五部分组成。
P|数据捕获模块负责枚举网卡、选择设备、打开设备、启动抓包和停止抓包，是整个系统获取原始网络数据的入口。
P|数据解析模块负责对链路层、网络层、传输层及部分应用层数据进行逐层剥离和结构化封装，生成统一的 PacketInfo 对象。
P|主动通信模块负责建立 TCP 客户端、TCP 服务端或 UDP 会话，支持文本发送、十六进制发送、大文件分块发送以及接收端粘包拆包处理。
P|数据监测模块负责让用户定义遥测规则，对通信或抓包得到的载荷执行字节截取、字节序转换、位掩码提取和数学运算，以输出有业务意义的监测数值。
P|数据展示模块负责以列表、树形、十六进制和文本等多种视图呈现数据，并支持筛选、复制、明细查看和状态联动。
H2|2.3 运行环境
P|本系统为桌面端应用程序，可直接部署在具备网络接口的个人计算机上运行，适合实验室、开发环境、课程设计环境以及局域网调试场景。
H3|2.3.1 硬件环境
P|处理器：Intel Core i5 或同等性能以上处理器。
P|内存：8GB 及以上。
P|存储：可用磁盘空间 500MB 以上，如需进行文件传输测试建议保留更大空间。
P|网络设备：至少具备一块可正常工作的有线网卡、无线网卡或虚拟网卡，并支持抓包驱动正常工作。
P|显示设备：建议分辨率不低于 1920×1080，以便同时观察抓包表格、协议树和十六进制视图。
H3|2.3.2 软件环境
P|操作系统：Windows 10/11 64 位；Linux 环境可支持 Ubuntu 20.04/22.04。
P|开发工具：Qt Creator、CLion、CMake、Git。
P|开发语言：C++17。
P|界面与基础库：Qt6 Core、Gui、Widgets、Network。
P|抓包依赖：Windows 使用 Npcap SDK，Linux 使用 Libpcap。
H2|2.4 系统的关键技术
P|（1）Qt 信号与槽机制。系统使用跨对象、跨线程的信号槽机制完成抓包结果上送、界面刷新、主动通信回调和监测结果广播，降低了耦合度并提高了线程间通信安全性。
P|（2）抽象工厂式抓包驱动适配。通过 AbstractSniffer 抽象统一接口，由 SnifferFactory 根据编译平台返回 WinSniffer 或 LinuxSniffer，实现跨平台底层驱动封装。
P|（3）多层协议解析技术。PacketProcessor 对原始字节流进行链路层、IP 层、TCP/UDP 层和应用层特征识别，支持 Ethernet、IPv4、IPv6、TCP、UDP 以及常见 HTTP/TLS 特征摘要提取。
P|（4）自定义传输协议与粘包拆包处理。主动通信模块使用 TransferHeader 定义 13 字节固定头，包含魔数、消息类型、序列号和载荷长度，并基于 recvBuffer 状态机解决 TCP 粘包和拆包问题。
P|（5）字节级数据监测与计算流水线。MonitorRule 将字节偏移、位偏移、位长度、数据类型和数学运算串联起来，实现对工业载荷或私有协议数据的规则化解析。
H1|3 功能模块设计说明
H2|3.1 功能模块列表
P|系统功能模块划分如下。
P|（1）数据捕获模块，模块编号 DS_CAPTURE_01。
P|（2）数据解析模块，模块编号 DS_PARSE_02。
P|（3）主动通信模块，模块编号 DS_COMM_03。
P|（4）数据监测模块，模块编号 DS_MONITOR_04。
P|（5）数据展示模块，模块编号 DS_VIEW_05。
H2|3.2 数据捕获模块
H3|3.2.1 模块编号和功能描述
P|模块编号：DS_CAPTURE_01。
P|本模块负责与底层抓包驱动交互，完成网卡设备枚举、目标设备打开、抓包启动、抓包停止和设备关闭等功能，并将采集到的原始报文交给数据解析模块处理。
H3|3.2.2 操作者
P|本模块的直接操作者为普通用户、测试人员和开发人员。
H3|3.2.3 与本模块相关的数据结构
P|NetworkInterface 结构体用于保存网卡名称、描述信息和 IP 地址，是设备选择界面的基础数据源。
P|AbstractSniffer 为模块核心抽象接口，定义 getAllDevices、openDevice、startCapture、stopCapture、closeDevice 等标准操作。
P|WinSniffer 和 LinuxSniffer 分别在不同操作系统上完成驱动调用，是本模块的具体实现对象。
H3|3.2.4 界面设计与说明
P|模块主要通过 DeviceSelectDialog 和 CaptureTaskForm 完成界面交互。用户先在设备选择窗口中查看系统网卡列表，再选择目标网卡创建抓包任务页。抓包任务页提供开始、停止、清空、过滤和右键菜单等操作入口。
H3|3.2.5 输入信息
P|输入信息包括：用户选择的网卡名称、是否允许抓包、过滤条件、开始或停止操作指令。
H3|3.2.6 输出信息
P|输出信息包括：设备列表、抓包状态变化结果、原始报文数据流以及供后续解析使用的底层字节流。
H3|3.2.7 算法
P|模块首先调用 getAllDevices 获取网卡信息列表并展示给用户；当用户选择目标设备后，系统调用 openDevice 打开网卡句柄；开始抓包后，在后台线程中循环读取 pcap 数据，并通过 packetCaptured 信号把原始数据与链路类型传递给解析模块；停止抓包时释放句柄并恢复界面状态。
H3|3.2.8 对象时序说明
P|典型时序为：用户发起抓包任务，CaptureTaskForm 调用 AbstractSniffer 打开设备并启动抓包，底层驱动持续捕获报文，通过 packetCaptured 信号通知 PacketProcessor 进行解析，再由界面异步接收结果并更新列表。
H3|3.2.9 模块各对象的封装
P|模块内部封装了设备管理、抓包线程控制和原始数据上送三个职责。界面对象不直接依赖平台驱动实现，而是仅依赖 AbstractSniffer 抽象接口，从而保证模块具备良好的替换性和可维护性。
H2|3.3 数据解析模块
H3|3.3.1 模块编号和功能描述
P|模块编号：DS_PARSE_02。
P|本模块负责对抓包模块或主动通信模块传入的二进制载荷进行协议解析，将非结构化原始字节流转换为结构化 PacketInfo 数据，供展示模块和监测模块统一使用。
H3|3.3.2 操作者
P|本模块无直接人工操作者，属于系统后台自动执行模块。
H3|3.3.3 与本模块相关的数据结构
P|PacketInfo 用于保存时间戳、长度、协议、源地址、目的地址、端口、摘要、原始数据和链路类型等解析结果。
P|ProtocolHeader、PacketDefinition 等头文件定义了以太网、IPv4、IPv6、TCP、UDP 等协议结构，是逐层解析的重要基础。
H3|3.3.4 界面设计与说明
P|本模块本身不直接提供独立页面，其输出结果通过 CaptureTaskForm 的数据列表与 PacketDetailDialog 的协议树界面呈现给用户。
H3|3.3.5 输入信息
P|输入信息包括：原始报文字节数组、报文长度、链路层类型以及部分上层模块附带的上下文信息。
H3|3.3.6 输出信息
P|输出信息为 PacketInfo 对象以及在必要时生成的应用层摘要信息，例如 HTTP 请求首行、TLS 握手标识等。
H3|3.3.7 算法
P|模块首先识别链路层类型并解析链路头部；随后根据以太类型字段判断网络层协议，分别进入 IPv4 或 IPv6 解析分支；再依据 IP 协议号判断进入 TCP、UDP 等传输层分支；对于 TCP/UDP 载荷，根据端口和载荷特征推断部分应用层协议类型；最后将结果统一封装到 PacketInfo 中并发送 packetProcessed 信号。
H3|3.3.8 对象时序说明
P|AbstractSniffer 或主动通信界面产生输入数据后，PacketProcessor::packetReceived 接收字节流并执行 processParse、parseEthernet、parseIPv4、parseIPv6、parseTransport 等函数，完成解析后向界面广播 packetProcessed。
H3|3.3.9 模块各对象的封装
P|模块将解析功能封装为 PacketProcessor 类，外部只需调用 packetReceived 槽函数即可完成解析。各层协议解析函数作为内部静态函数存在，既保证了解析流程的清晰性，也避免了不必要的状态耦合。
H2|3.4 主动通信模块
H3|3.4.1 模块编号和功能描述
P|模块编号：DS_COMM_03。
P|本模块负责主动建立网络连接并发送或接收数据，支持 TCP 客户端、TCP 服务端、UDP 通信三种模式，支持普通文本发送、十六进制发送、分块文件发送、序列统计以及接收内容展示。
H3|3.4.2 操作者
P|本模块的直接操作者为开发人员、测试人员和调试人员。
H3|3.4.3 与本模块相关的数据结构
P|NetConfig 结构体保存协议、角色、IP 地址和端口，是建立连接的基础配置。
P|TransferHeader 和 MsgType 定义了主动通信模块的应用层报文格式，分别用于文本消息、文件头、文件块和传输结束标记。
P|recvBuffer、sendSequence、expectedRecvSeq 等成员用于实现发送控制、接收重组和丢包统计。
H3|3.4.4 界面设计与说明
P|模块通过 NetConfigDialog 收集通信参数，通过 CommTaskForm 承载具体的连接、发送、暂停、测速、收发记录和文件传输操作。界面上区分本端配置区、发送区、接收显示区和状态统计区。
H3|3.4.5 输入信息
P|输入信息包括：协议类型、连接角色、目标 IP、目标端口、待发送文本、十六进制数据、待发送文件路径和发送间隔配置等。
H3|3.4.6 输出信息
P|输出信息包括：连接建立结果、发送成功或失败信息、接收数据内容、文件接收结果、发送与接收速率、序列统计和丢包统计等。
H3|3.4.7 算法
P|模块先根据 NetConfig 创建对应的 QTcpSocket、QTcpServer 或 QUdpSocket，再通过 setupNetworkSignals 绑定底层信号；普通消息发送调用 sendWithHeader 统一封装协议头；文件发送时先发送 FileHeader，再由 sendNextFileChunk 按块读取文件并写入网络缓冲区；接收端在 onReadyRead 中使用 recvBuffer 进行包头定位、长度校验和消息分发，从而处理 TCP 粘包和拆包问题。
H3|3.4.8 对象时序说明
P|用户输入通信参数并点击连接后，CommTaskForm 创建网络对象并建立连接；发送消息时 CommTaskForm 组装 TransferHeader 后写入 Socket；接收数据时底层网络对象触发 readyRead，由 CommTaskForm 解包并刷新界面，必要时把载荷转发给主窗口用于监测分析。
H3|3.4.9 模块各对象的封装
P|模块将网络配置收集、底层连接管理、消息封装、文件传输控制和界面更新集中封装在 CommTaskForm 内部。协议头定义与业务界面分离，便于后期替换报文格式或扩展新的消息类型。
H2|3.5 数据监测模块
H3|3.5.1 模块编号和功能描述
P|模块编号：DS_MONITOR_04。
P|本模块负责对主动通信载荷或抓包得到的应用层字节流进行规则化分析，实现工业报文参数提取、字节序处理、位段截取和数学换算。
H3|3.5.2 操作者
P|本模块的直接操作者为高级用户、调试人员和需要观察业务参数的测试人员。
H3|3.5.3 与本模块相关的数据结构
P|MonitorRule 是本模块的核心规则结构体，包含参数名、帧标识、字节偏移、输入数据类型、位偏移、位长度、输出数据类型和数学运算序列。
P|MathOperation 用于定义加减乘除操作，是物理量换算流水线的最小计算单元。
H3|3.5.4 界面设计与说明
P|模块通过 MonitorSettingsDialog 提供规则配置界面。用户可新增、编辑、删除监测参数，并为每个参数配置字节位置、数据类型、位提取范围及换算公式。配置结果会回传给 MainWindow 保存，供运行期统一调用。
H3|3.5.5 输入信息
P|输入信息包括：用户配置的 MonitorRule 列表，以及来自抓包模块或主动通信模块的原始载荷数据。
H3|3.5.6 输出信息
P|输出信息包括：各监测参数的解析值、异常值、无效值以及可显示在界面中的业务化结果。
H3|3.5.7 算法
P|模块先根据 frameId 校验载荷是否属于目标帧，再根据输入数据类型确定读取字节数；整型使用大端序转换，浮点型采用 memcpy 安全还原；若配置了位偏移和位长度，则执行右移与掩码提取；最后按 MathOperation 列表依次执行加减乘除运算，得到最终监测值。
H3|3.5.8 对象时序说明
P|用户先在 MonitorSettingsDialog 中完成规则配置并提交给 MainWindow；运行时 MainWindow 在收到 payloadCaptured 信号后遍历规则列表，逐条调用 extractAndCalculate 计算监测值，再把结果交给界面显示或进一步分析。
H3|3.5.9 模块各对象的封装
P|模块把“规则定义”和“规则执行”统一封装在数据结构内部，实现了配置驱动的解析模式。外部调用者无需了解底层位运算和字节序细节，只需提供载荷即可获得结果。
H2|3.6 数据展示模块
H3|3.6.1 模块编号和功能描述
P|模块编号：DS_VIEW_05。
P|本模块负责将系统采集和处理后的数据以列表、树状和十六进制等多种形式进行展示，并提供过滤、查看详情、复制和状态提示等交互能力。
H3|3.6.2 操作者
P|本模块的直接操作者为所有系统使用者。
H3|3.6.3 与本模块相关的数据结构
P|PacketInfo 是列表展示与详情展示的核心数据对象；QTableWidget、QTreeWidget、QTextEdit 等 Qt 组件构成不同视图载体；allPackets 用于保存当前任务页中的历史报文列表。
H3|3.6.4 界面设计与说明
P|抓包结果在 CaptureTaskForm 的表格中按时间顺序展示，列内容包括时间戳、协议类型、源地址、目的地址、端口、长度和摘要。用户双击或右键某条记录后，可在 PacketDetailDialog 中查看协议树和原始十六进制内容。主动通信模块则在接收区实时显示文本或文件传输状态。
H3|3.6.5 输入信息
P|输入信息包括：PacketInfo 解析结果、原始报文、过滤条件、右键菜单操作以及用户双击查看详情的指令。
H3|3.6.6 输出信息
P|输出信息包括：抓包表格、协议明细树、Hex 视图、过滤结果、复制到剪贴板的数据以及界面状态反馈。
H3|3.6.7 算法
P|模块采用“先缓存、后展示”的方式工作。收到新的 PacketInfo 后先加入 allPackets，再根据当前过滤条件判断是否写入表格；用户查看详情时，通过原始报文偏移动态构建协议树节点，并同步生成十六进制文本显示内容。
H3|3.6.8 对象时序说明
P|PacketProcessor 输出 packetProcessed 后，CaptureTaskForm 调用 addPacketToTable 更新界面；用户发起过滤操作时，界面遍历 allPackets 重新判断显示；用户打开详情窗口时，PacketDetailDialog 根据 rawData 和 linkType 构建解析树并展示。
H3|3.6.9 模块各对象的封装
P|数据展示模块将结果展示、过滤控制和详情查看封装在不同界面对象中，界面仅依赖结构化数据而不直接参与底层解析，保证了显示逻辑与业务逻辑的分离。
H1|4 视图设计
H2|4.1 界面风格设计
P|系统采用典型的桌面应用布局风格，整体界面以功能区明确、操作路径清晰、信息密度适中为原则。菜单栏负责创建任务和调用配置功能，中心区域采用标签页方式管理多个任务窗口，以满足抓包、通信和分析并行进行的需求。
P|界面风格以实用性为主，优先保证数据读取效率。表格、树形控件和文本区域均采用规整布局，减少装饰性元素，以提升网络调试场景下的观察效率。
H2|4.2 主界面设计
P|主界面由菜单栏、标签页容器和全局配置入口组成。MainWindow 负责创建抓包任务、通信任务和监测规则配置窗口，并维护全局 MonitorRule 列表。用户可同时打开多个任务页，以便对不同网卡或不同通信会话进行并行观察。
H2|4.3 抓包任务界面设计
P|抓包任务界面由顶部控制区和中部数据表格区组成。控制区包含开始、停止、清空、过滤等按钮以及过滤条件输入框。数据表格用于实时展示抓包结果，支持右键菜单、复制和查看详情等操作。
P|界面重点突出实时性与可读性，报文摘要和关键信息应尽量在主表格中即可完成初步判断，减少用户频繁切换窗口的成本。
H2|4.4 通信任务界面设计
P|通信任务界面由连接配置区、发送区、接收区、文件传输区和状态统计区构成。连接配置区展示协议、角色、IP 与端口等基础信息；发送区支持文本、十六进制和文件发送；接收区显示收到的内容；状态区显示发送进度、速度和丢包等统计信息。
H2|4.5 遥测规则配置界面设计
P|遥测规则配置界面使用表格与表单组合方式。左侧或上方表格展示已有规则，右侧或下方表单用于编辑规则字段，包括参数名称、帧标识、字节偏移、输入类型、位偏移、位长度和数学运算项。该设计便于用户快速维护多条规则。
H2|4.6 数据包详情界面设计
P|数据包详情界面采用上下分区布局。上方使用协议树展示链路层、网络层、传输层和应用层字段，下方使用十六进制与 ASCII 对照区域展示原始数据。用户点击某个字段后，可结合偏移和长度定位到底层字节区间，提升协议分析直观性。
H1|5 内部接口设计
H2|5.1 抓包驱动接口
H3|5.1.1 getAllDevices
P|接口定义位置为 AbstractSniffer。输入为空，输出为 QList<NetworkInterface>。功能是枚举当前系统可用网卡及其描述信息，供设备选择界面展示使用。
H3|5.1.2 openDevice
P|输入为设备名称，输出为布尔值。功能是依据用户选择打开目标网卡句柄，为后续抓包建立底层访问通道。若设备不可用或权限不足，返回失败。
H3|5.1.3 startCapture、stopCapture、closeDevice
P|这组接口负责抓包生命周期管理。startCapture 启动后台抓包循环，stopCapture 停止抓包过程，closeDevice 负责关闭句柄和释放底层资源。
H3|5.1.4 packetCaptured 信号
P|该信号由底层驱动模块发出，输出原始数据指针、长度和链路类型，是抓包模块与解析模块之间的核心异步接口。
H2|5.2 数据解析接口
H3|5.2.1 packetReceived
P|接口定义于 PacketProcessor，输入为原始字节流、报文长度和链路类型。该槽函数是解析流程的统一入口，负责调度各层协议解析函数。
H3|5.2.2 packetProcessed
P|该信号输出 PacketInfo 结构体。其意义在于把解析结果广播给界面层和其他业务模块，避免多个模块重复解析同一份数据。
H2|5.3 主窗口协调接口
H3|5.3.1 dlg_capture
P|主窗口调用该接口打开设备选择对话框，并根据用户结果创建新的抓包任务页。
H3|5.3.2 onActionTcpIpTriggered
P|该接口响应菜单命令，创建网络配置对话框并生成主动通信任务页。
H3|5.3.3 onActionMonitorSettingsTriggered
P|该接口用于打开监测规则配置界面，获取并保存全局规则列表。
H3|5.3.4 onPayloadCaptured
P|该接口用于接收来自抓包页或通信页的载荷数据，并使用全局规则执行监测分析，实现不同任务页之间的统一监测入口。
H2|5.4 抓包任务页接口
H3|5.4.1 btn_start 与 btn_stop
P|这两个接口分别对应抓包开始和停止操作。btn_start 负责检查设备状态并启动抓包，btn_stop 用于终止抓包、恢复按钮状态和停止后续数据写入。
H3|5.4.2 btn_clear 与 btn_filter
P|btn_clear 负责清空当前显示列表和缓存；btn_filter 根据用户输入的协议、IP、端口等条件对 allPackets 中的记录执行二次过滤。
H3|5.4.3 packetParsed
P|该接口接收 PacketProcessor 输出的 PacketInfo，并调用 addPacketToTable 进行界面刷新，是抓包结果展示链路上的关键节点。
H3|5.4.4 payloadCaptured 信号
P|当抓包页需要把某些载荷交由其他模块处理时，通过 payloadCaptured 信号向主窗口上送数据，实现监测联动。
H2|5.5 主动通信接口
H3|5.5.1 btn_connect
P|该接口根据 NetConfig 内容创建并初始化 TCP 或 UDP 对象，完成连接或监听建立，是主动通信模块的入口接口。
H3|5.5.2 btn_send 与 sendWithHeader
P|btn_send 负责获取用户输入并组织发送流程；sendWithHeader 负责在实际发送前添加 TransferHeader 协议头，统一文本消息、文件块和控制消息的编码格式。
H3|5.5.3 onReadyRead
P|该接口是接收流程核心入口。当 Socket 有数据到达时，接口将读取网络缓冲区内容并追加到 recvBuffer，再依据协议头完成解包、重组和分发。
H3|5.5.4 sendNextFileChunk、onBytesWritten 与 sendTimeout
P|这三个接口共同承担文件发送控制。sendNextFileChunk 负责读取下一块文件内容，onBytesWritten 用于根据底层缓冲区释放情况接力发送，sendTimeout 则用于定时发送模式下的流控。
H2|5.6 配置与展示接口
H3|5.6.1 NetConfigDialog::getConfig
P|该接口输出用户填写的通信配置，是通信任务创建前的参数入口。
H3|5.6.2 MonitorSettingsDialog::getRules 与 setRules
P|这组接口分别用于读取当前规则列表和回填既有规则，是监测规则持久化与编辑的基础接口。
H3|5.6.3 PacketDetailDialog::buildTree
P|该接口接收原始报文和链路类型，根据协议层次动态构建树形节点，并同步生成底部原始数据展示内容，是详情查看功能的核心接口。
H1|6 系统出错处理设计
H2|6.1 出错信息
P|系统可能出现的错误主要包括以下几类：一是抓包驱动未安装或权限不足，导致无法枚举设备或打开网卡；二是网络连接失败，导致主动通信无法建立会话；三是接收数据格式异常，导致协议头校验失败或载荷长度不合法；四是文件读写失败，导致大文件发送或接收中断；五是监测规则配置错误，导致结果为空或出现无效值。
P|对于上述错误，系统应尽量通过消息框、状态栏或日志文本向用户给出明确提示，包括错误原因、可能影响和建议处理方式。
H2|6.2 补救措施
P|针对抓包相关错误，系统应提示用户检查 Npcap/Libpcap 是否正确安装，并确认当前进程是否具有管理员权限；针对网络连接错误，应提示检查目标 IP、端口、协议类型以及服务端是否已启动；针对协议解包错误，应丢弃非法数据帧并继续处理后续数据，防止单个异常报文导致程序整体崩溃。
P|针对文件传输错误，系统应在关闭文件句柄后提示用户重新选择文件或重试发送；针对监测规则错误，系统应在规则保存前增加字段合法性检查，并在计算失败时返回 NaN 或空值而不是直接中断程序。
P|总体上，系统应坚持“错误可提示、资源可释放、界面可恢复、后续流程可继续”的设计原则，在异常情况下尽量维持主界面的可用性和任务数据的安全性。
'@

'@

function Add-BodyParagraph {
    param($Selection, [string]$Text)

    $Selection.Style = -1
    $Selection.Font.NameFarEast = "宋体"
    $Selection.Font.Name = "Times New Roman"
    $Selection.Font.Size = 12
    $Selection.Font.Bold = 0
    $Selection.ParagraphFormat.Alignment = 0
    $Selection.ParagraphFormat.FirstLineIndent = 21
    $Selection.ParagraphFormat.SpaceAfter = 0
    $Selection.TypeText($Text)
    $Selection.TypeParagraph()
}

function Add-Heading {
    param($Selection, [int]$Level, [string]$Text)

    switch ($Level) {
        1 { $Selection.Style = -2 }
        2 { $Selection.Style = -3 }
        3 { $Selection.Style = -4 }
    }
    $Selection.TypeText($Text)
    $Selection.TypeParagraph()
}

$word = $null
$doc = $null

try {
    $word = New-Object -ComObject Word.Application
    $word.Visible = $false
    $word.DisplayAlerts = 0

    $doc = $word.Documents.Open($workspaceDoc)

    $start = $null
    foreach ($paragraph in $doc.Paragraphs) {
        $text = $paragraph.Range.Text.Replace("`r", "").Replace("`a", "").Trim()
        if ($text -eq "引言") {
            $start = $paragraph.Range.Start
            break
        }
    }

    if ($null -eq $start) {
        throw "未找到正文起始标题“引言”。"
    }

    $deleteRange = $doc.Range($start, $doc.Content.End - 1)
    $deleteRange.Delete()

    $selection = $word.Selection
    $selection.SetRange($start, $start)

    $normalizedContent = [regex]::Replace($content, '([^\r\n])(H1\||H2\||H3\||P\|)', '$1' + "`n" + '$2')

    foreach ($line in ($normalizedContent -split "`r?`n")) {
        if ([string]::IsNullOrWhiteSpace($line)) {
            continue
        }

        $parts = $line.Split("|", 2)
        $kind = $parts[0]
        $text = $parts[1]

        switch ($kind) {
            "H1" { Add-Heading -Selection $selection -Level 1 -Text $text }
            "H2" { Add-Heading -Selection $selection -Level 2 -Text $text }
            "H3" { Add-Heading -Selection $selection -Level 3 -Text $text }
            "P"  { Add-BodyParagraph -Selection $selection -Text $text }
        }
    }

    foreach ($toc in $doc.TablesOfContents) {
        $toc.Update()
    }

    $doc.Repaginate()
    $doc.SaveAs([ref]$outputDoc)
    $doc.SaveAs([ref]$externalOutputDoc)
    $doc.Close()
    $word.Quit()

    Write-Output "DONE"
    Write-Output $outputDoc
    Write-Output $externalOutputDoc
}
finally {
    if ($doc -ne $null) {
        try { $doc.Close([ref]0) } catch {}
    }
    if ($word -ne $null) {
        try { $word.Quit() } catch {}
    }
}
