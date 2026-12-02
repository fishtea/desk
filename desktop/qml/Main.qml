import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    visible: true
    width: 1180
    height: 760
    minimumWidth: 960
    minimumHeight: 620
    title: "AI 文件管家"
    color: "#f5f7fb"

    property string taskText: ""
    property string taskStatus: core.status

    header: ToolBar {
        RowLayout { anchors.fill: parent; anchors.margins: 14
            Label { text: "AI 文件管家"; font.pixelSize: 22; font.bold: true; color: "#14213d" }
            Label { text: "本地优先 · Windows PC 正式版"; color: "#667085"; Layout.leftMargin: 12 }
            Item { Layout.fillWidth: true }
            Button { text: "设置"; onClicked: taskStatus = "设置中心将在 Core 接入后打开" }
        }
    }

    RowLayout { anchors.fill: parent; anchors.margins: 22; spacing: 18
        Rectangle { Layout.preferredWidth: 220; Layout.fillHeight: true; radius: 14; color: "#ffffff"
            ColumnLayout { anchors.fill: parent; anchors.margins: 14; spacing: 8
                Label { text: "工作台"; font.pixelSize: 16; font.bold: true; color: "#14213d" }
                Repeater { model: ["对话操作", "本地检索", "PDF 工具", "智能整理", "压缩与安全", "知识库"]
                    delegate: Button { text: modelData; Layout.fillWidth: true; flat: true; horizontalAlignment: Text.AlignLeft; onClicked: taskStatus = modelData + "模块" }
                }
                Item { Layout.fillHeight: true }
                Label { text: "免费版 · 本地处理"; color: "#667085" }
            }
        }

        ColumnLayout { Layout.fillWidth: true; Layout.fillHeight: true; spacing: 16
            Rectangle { Layout.fillWidth: true; Layout.preferredHeight: 170; radius: 14; color: "#14213d"
                ColumnLayout { anchors.fill: parent; anchors.margins: 22
                    Label { text: "用一句话处理电脑里的文件"; color: "white"; font.pixelSize: 26; font.bold: true }
                    Label { text: "文件默认留在本机，所有改动先预览、确认后执行。"; color: "#c7d2fe"; font.pixelSize: 14 }
                    Item { Layout.fillHeight: true }
            Label { text: core.status; color: "#a5b4fc" }
                }
            }

            Label { Layout.fillWidth: true; text: "运行环境：" + core.healthMessage; color: "#667085"; wrapMode: Text.Wrap }

            Rectangle { Layout.fillWidth: true; Layout.fillHeight: true; radius: 14; color: "#ffffff"
                ColumnLayout { anchors.fill: parent; anchors.margins: 22; spacing: 14
                    Label { text: "对话操作中心"; font.pixelSize: 18; font.bold: true; color: "#14213d" }
                    TextArea { id: command; Layout.fillWidth: true; Layout.preferredHeight: 100; text: core.selectedPath.length ? "处理选中文件：" + core.selectedPath : ""; placeholderText: "例如：把桌面上的合同合并、脱敏并加密压缩"; wrapMode: TextArea.Wrap; onTextChanged: taskText = text }
                    DropArea { Layout.fillWidth: true; Layout.preferredHeight: 42; onDropped: function(drop) { if (drop.urls.length > 0) { core.setSelectedPath(drop.urls[0].toLocalFile()); taskStatus = "已接收拖入文件，请输入指令并生成执行计划"; } } Rectangle { anchors.fill: parent; radius: 8; color: parent.containsDrag ? "#e0e7ff" : "#f8fafc"; border.color: "#c7d2fe"; Label { anchors.centerIn: parent; text: "将文件或文件夹拖到这里"; color: "#667085" } } }
                    RowLayout { Layout.fillWidth: true
                        Button { text: "生成执行计划"; highlighted: true; onClicked: core.preview(taskText) }
                        Button { text: "执行"; enabled: core.planPreview.length > 0; onClicked: core.confirmAndStart() }
                        Button { text: "取消任务"; enabled: core.planPreview.length > 0; onClicked: core.cancel() }
                        Button { text: "标记完成"; onClicked: core.finishSuccess() }
                        Button { text: "撤销上次操作"; onClicked: core.undo() }
                        Item { Layout.fillWidth: true }
                        Label { text: "风险：" + (taskText.indexOf("删除") >= 0 ? "高" : "中" ); color: "#b54708" }
                    }
                    Rectangle { Layout.fillWidth: true; Layout.fillHeight: true; color: "#f8fafc"; radius: 10
                        Column { anchors.fill: parent; anchors.margins: 18; spacing: 10
                            Label { text: "执行计划预览"; font.bold: true; color: "#344054" }
                            Label { text: core.planPreview.length ? core.planPreview : "1. 查找已授权目录中的目标文件\n2. 预览将要修改的文件\n3. 用户确认后执行并写入操作日志"; color: "#667085"; wrapMode: Text.Wrap; lineHeight: 1.4 }
                        }
                    }
                }
            }
        }
    }
}
