import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    visible: true
    width: 500
    height: 650
    title: "Quản lý sinh viên"

    property int editIndex: -1

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 10

        // INPUT
        RowLayout {
            spacing: 5

            TextField {
                id: nameField
                placeholderText: "Tên"
                Layout.fillWidth: true
            }

            TextField {
                id: ageField
                placeholderText: "Tuổi"
                width: 60
            }

            TextField {
                id: classField
                placeholderText: "Lớp"
                width: 80
            }
        }

        Button {
            text: editIndex === -1 ? "Thêm" : "Cập nhật"

            onClicked: {
                if (editIndex === -1) {
                    studentModel.addStudent(nameField.text,
                                            parseInt(ageField.text),
                                            classField.text)
                } else {
                    studentModel.updateStudent(editIndex,
                                               nameField.text,
                                               parseInt(ageField.text),
                                               classField.text)
                    editIndex = -1
                }

                nameField.text = ""
                ageField.text = ""
                classField.text = ""
            }
        }

        TextField {
            id: searchField
            placeholderText: "🔍 Tìm kiếm..."
        }

        // LIST
        ListView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 8
            model: studentModel

            delegate: Rectangle {
                width: parent.width
                height: 70
                radius: 10
                color: "#ffffff"
                border.color: "#dddddd"

                visible: name.toLowerCase().includes(searchField.text.toLowerCase())

                // shadow fake
                Rectangle {
                    anchors.fill: parent
                    anchors.margins: -1
                    radius: 10
                    color: "#22000000"
                    z: -1
                }

                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 10

                    ColumnLayout {
                        Layout.fillWidth: true

                        Text {
                            text: name
                            font.bold: true
                            font.pixelSize: 16
                        }

                        Text {
                            text: "Tuổi: " + age + " | Lớp: " + className
                            color: "#666"
                        }
                    }

                    Button {
                        text: "✏️"
                        onClicked: {
                            nameField.text = name
                            ageField.text = age
                            classField.text = className
                            editIndex = index
                        }
                    }

                    Button {
                        text: "🗑"
                        onClicked: confirmDialog.open()
                    }

                    Dialog {
                        id: confirmDialog
                        title: "Xác nhận"
                        modal: true

                        Column {
                            spacing: 10
                            padding: 10

                            Text { text: "Bạn chắc chắn muốn xóa?" }

                            Row {
                                spacing: 10

                                Button {
                                    text: "Hủy"
                                    onClicked: confirmDialog.close()
                                }

                                Button {
                                    text: "Xóa"
                                    onClicked: {
                                        studentModel.removeStudent(index)
                                        confirmDialog.close()
                                    }
                                }
                            }
                        }
                    }
                }

                // animation khi xuất hiện
                opacity: 0
                Behavior on opacity {
                    NumberAnimation { duration: 300 }
                }

                Component.onCompleted: opacity = 1
            }
        }
    }
}