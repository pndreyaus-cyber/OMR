import QtQuick 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    visible: true
    width: 1440
    height: 900
    title: qsTr("Hello, World!")

    StackView {
        id: stackView
        initialItem: mainPage
        anchors.fill: parent
    }

    Component {
        id: mainPage

        Page {
            Column{
                width : 700
                anchors.centerIn : parent
                ToDoList{
                }
                Button {
                    id: showFalseImage
                    text: qsTr("Показать")
                    width : parent.width
                    onClicked: {
                        toDoList.source = toDoList.currentPath()
                        toDoList.recognisedTable = toDoList.recogniseTable();
                        stackView.push(helloPage)
                    }
                }
                Button {
                    id: uploadTrueImage
                    width : parent.width
                    text: qsTr("Загрузить правильные ответы")
                    onClicked: {
                        toDoList.uploadTrueImage()
                    }
                }
                Button {
                    id: showTrueImage
                    width : parent.width
                    text: qsTr("Показать правильные ответы")
                    onClicked: {
                        toDoList.source = toDoList.trueSource();
                        toDoList.recognisedTable = toDoList.recogniseTable();
                        stackView.push(helloPage)
                    }
                }
                Button {
                    id: checkButton
                    width : parent.width
                    text: qsTr("Проверить выбранные тесты")
                    onClicked: {
                        toDoList.mistakesText = toDoList.mistakes();
                        stackView.push(mistakesPage)
                    }
                }
            }
        }
    }

    Component {
        id: helloPage

        Page {
            Button {
                anchors.left: parent.left
                anchors.top: parent.top
                text: qsTr("Назад")
                onClicked: {
                    stackView.pop()
                }
            }
            Column {
                anchors.centerIn: parent
                spacing: 10

                Image {
                    id: displayImage
                    source: toDoList.source  // Replace with your image path
                    width: 500
                    fillMode: Image.PreserveAspectFit
                }
                Text {
                    id : displayText
                    width: parent.width
                    wrapMode: Text.WordWrap//"WordWrap"   
                    elide:Text.ElideRight
                    text : toDoList.recognisedTable
                }
            }
        }
    }

    Component {
        id: mistakesPage

        Page {
            width : 900
            Button {
                anchors.left: parent.left
                anchors.top: parent.top
                text: qsTr("Назад")
                onClicked: {
                    stackView.pop()
                }
            }
            Column {
                anchors.centerIn: parent
                spacing: 10
                Text {
                    id : mistakesTextField
                    width: 700
                    wrapMode: Text.WordWrap//"WordWrap"   
                    elide:Text.ElideRight
                    text : toDoList.mistakesText
                }
            }
        }
    }

}
