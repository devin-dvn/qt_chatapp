import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: window
    visible: true
    width: 360
    height: 600
    title: "PS Messenger Clone " + PROJECT_VERSION

    // --- 색상 테마 정의 ---
    readonly property color mainBlue: "#0088D1"    // 상단 헤더 블루
    readonly property color bgGray: "#F2F5F7"      // 왼쪽 트리 영역/배경 회색
    readonly property color borderGray: "#D1D9E0"  // 구분선/테두리
    readonly property color textBlack: "#333333"   // 기본 텍스트
    readonly property color textGray: "#777777"    // 부서명 등 부가 텍스트

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // 1. 상단 블루 헤더 (아이콘 바)
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 50
            color: mainBlue

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 15
                anchors.rightMargin: 15
                spacing: 20 // 아이콘 간격

                // 아이콘 리스트 정의
                readonly property var icons: [
                    { name: "채팅", icon: "assets/icons/icon_chat.png", notify: true },
                    { name: "쪽지", icon: "assets/icons/icon_letter.png", notify: true },
                    { name: "메모", icon: "assets/icons/icon_note.png", notify: false },
                    { name: "설정", icon: "assets/icons/icon_settings.png", notify: false }
                ]

                Repeater {
                    model: parent.icons
                    delegate: Item {
                        width: 32
                        height: 32
                        Layout.alignment: Qt.AlignVCenter

                        // 아이콘 이미지 (가정)
                        Image {
                            anchors.fill: parentz
                            source: modelData.icon
                            sourceSize: Qt.size(32, 32)
                            smooth: true
                            // visible: false // 실제 파일 없을 때 대비
                        }

                        // 이미지 대신 임시 도형 (현재 이미지 참고용)
                        // Rectangle {
                        //     anchors.fill: parent
                        //     color: "transparent"
                        //     border.color: "white"
                        //     border.width: 1.5
                        //     radius: 4
                        //     opacity: 0.7
                        // }

                        // 빨간색 'N' 배지 (알림)
                        Rectangle {
                            visible: modelData.notify
                            width: 14
                            height: 14
                            color: "#FF3B30" // iOS/PS Messenger 스타일 레드
                            radius: 7
                            border.color: mainBlue
                            border.width: 1
                            anchors.top: parent.top
                            anchors.right: parent.right
                            anchors.topMargin: -2
                            anchors.rightMargin: -4

                            Text {
                                text: "N"
                                color: "white"
                                font.pixelSize: 9
                                font.bold: true
                                anchors.centerIn: parent
                            }
                        }

                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: console.log(modelData.name + " 클릭됨")
                        }
                    }
                }

                Item { Layout.fillWidth: true } // 오른쪽 여백 밀어내기
            }
        }


        // 2. 사용자 정보 영역 (홍길동/과장)
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 80
            color: "white"

            RowLayout {
                anchors.fill: parent
                anchors.margins: 15
                spacing: 12

                // 프로필 이미지
                Rectangle {
                    width: 50; height: 50; radius: 25
                    color: "white"
                    border.color: borderGray
                    Text { anchors.centerIn: parent; text: "👤"; font.pixelSize: 25 }
                }

                ColumnLayout {
                    spacing: 2
                    Text {
                        text: "홍길동 / 과장 [팀원]"
                        font.bold: true; font.pixelSize: 15; color: textBlack
                    }
                    Text {
                        text: "에스원 / 인사팀"
                        font.pixelSize: 13; color: mainBlue
                    }
                }
            }
        }

        // 3. 조직도/채팅 탭 선택 (와이어프레임의 -, + 버튼 영역)
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 40
            color: bgGray
            border.color: borderGray
            border.width: 1

            Row {
                anchors.fill: parent
                Rectangle { width: 40; height: 40; color: mainBlue; Text { text: "-"; color: "white"; anchors.centerIn: parent } }
                Rectangle { width: 40; height: 40; color: "white"; border.color: borderGray; Text { text: "+"; anchors.centerIn: parent } }
            }
        }

        // 4. 메인 리스트 영역 (조직도 형태)
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "white"

            ListView {
                id: organizationView
                anchors.fill: parent
                clip: true
                model: userModel // C++에서 넘겨준 모델 사용

                delegate: ItemDelegate {
                    width: organizationView.width
                    height: 60

                    contentItem: RowLayout {
                        spacing: 15
                        Text {
                            text: "👤"
                            font.pixelSize: 20
                            Layout.leftMargin: 10
                        }
                        ColumnLayout {
                            spacing: 2
                            // 모델의 roleNames에서 정의한 이름을 그대로 사용
                            Text { text: userName + " [" + userRole + "]"; font.bold: true; color: textBlack }
                            Text { text: "에스원 / 인사팀"; font.pixelSize: 12; color: textGray }
                        }
                    }
                }
            }
        }
    }
}
