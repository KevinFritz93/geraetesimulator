import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: root
    width: 480
    height: 320
    visible: true
    title: "Gerätesimulator"

    DeviceController {
        id: controller

        onTransitionRejected: (eventName) => {
            messageLabel.text = eventName + " ist im Zustand "
                              + controller.stateName + " nicht erlaubt"
        }

        onStateChanged: messageLabel.text = ""
    }



    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12


        Label { text: "Zustand: " + controller.stateName; font.pixelSize: 20 }
                GridLayout {
                    columns: 3
                    Button { text: "Prepare"; onClicked: controller.prepare() }
                    Button { text: "Start";   onClicked: controller.start() }
                    Button { text: "Back";    onClicked: controller.back() }
                    Button { text: "Stop";    onClicked: controller.stop() }
                    Button { text: "Fault";   onClicked: controller.fault() }
                    Button { text: "Acknowledge";    onClicked: controller.acknowledge() }
            }
        }
    Label {
        id: messageLabel
        color: "firebrick"
        wrapMode: Text.WordWrap
        Layout.fillWidth: true
    }


    }