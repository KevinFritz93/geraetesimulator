import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: root
    width: 480
    height: 320
    visible: true
    title: "Gerätesimulator"

    DeviceController {                       // neu
        id: controller                 // neu
    }                               // neu

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        Label {
            text: "Fensterbreite: " + root.width + " px"
        }
        Label { text: "Zustand: " + controller.stateName; font.pixelSize: 20 }
                RowLayout {
                    Button { text: "Prepare"; onClicked: controller.prepare() }
                    Button { text: "Start";   onClicked: controller.start() }
                    Button { text: "Back";    onClicked: controller.back() }
            }
        }
    }