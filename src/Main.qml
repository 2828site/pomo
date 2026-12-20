import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import QtQuick.Shapes

ApplicationWindow {
    id: win
    width: 560
    height: 720
    minimumWidth: 560
    minimumHeight: 620
    visible: true
    title: "Pomo"
    color: theme.background

    Material.theme: theme.light ? Material.Light : Material.Dark
    Material.accent: theme.accent
    Material.background: theme.background
    Material.foreground: theme.foreground

    readonly property bool rightToLeft: Qt.application.layoutDirection === Qt.RightToLeft
    // The order matches Backend::Phase.
    readonly property int focusPhase: 0
    readonly property int shortBreakPhase: 1
    readonly property int longBreakPhase: 2
    // Focus fills in the theme's accent; breaks take their color from the palette.
    readonly property color phaseColor: backend.phase === win.focusPhase ? theme.accent
                                        : backend.phase === win.shortBreakPhase ? theme.colors.green
                                                                                 : theme.colors.blue
    readonly property string phaseTitle: backend.phase === win.focusPhase ? qsTr("Focus")
                                          : backend.phase === win.shortBreakPhase ? qsTr("Short break")
                                                                                   : qsTr("Long break")

    function formatTime(totalSeconds) {
        const total = Math.max(0, Math.round(totalSeconds))
        const minutes = Math.floor(total / 60).toLocaleString(Qt.locale(), 'd', 0).padStart(2, '0')
        const seconds = (total % 60).toLocaleString(Qt.locale(), 'd', 0).padStart(2, '0')
        return minutes + ':' + seconds
    }

    Shortcut { sequence: "?"; onActivated: help.opened ? help.close() : help.open() }
    Shortcut { sequence: "Q"; onActivated: Qt.quit() }
    Shortcut { sequence: "Space"; onActivated: backend.primaryAction() }
    Shortcut { sequence: "S"; onActivated: backend.skip() }
    Shortcut { sequence: "R"; onActivated: backend.reset() }

    // Right-to-left languages mirror the window; the Translator sets the
    // application's layout direction.
    Item {
        anchors.fill: parent
        LayoutMirroring.enabled: win.rightToLeft
        LayoutMirroring.childrenInherit: true

        ColumnLayout {
            anchors.centerIn: parent
            width: Math.min(parent.width - 48, 520)
            spacing: 28

            Label {
                objectName: "phaseLabel"
                Layout.alignment: Qt.AlignHCenter
                text: win.phaseTitle
                color: win.phaseColor
                font.pixelSize: 30
            }

            Item {
                id: ring
                objectName: "ring"
                Layout.alignment: Qt.AlignHCenter
                Layout.preferredWidth: 320
                Layout.preferredHeight: 320

                readonly property real stroke: 18
                readonly property real radius: Math.min(width, height) / 2 - stroke / 2
                readonly property real sweep: Math.min(359.9, Math.max(0, backend.progress * 360))

                Rectangle {
                    anchors.fill: parent
                    radius: width / 2
                    color: "transparent"
                    border.width: ring.stroke
                    border.color: Qt.rgba(theme.foreground.r, theme.foreground.g, theme.foreground.b, 0.14)
                    antialiasing: true
                }

                Shape {
                    anchors.fill: parent
                    antialiasing: true
                    visible: backend.progress > 0
                    ShapePath {
                        strokeColor: win.phaseColor
                        strokeWidth: ring.stroke
                        fillColor: "transparent"
                        capStyle: ShapePath.RoundCap
                        PathAngleArc {
                            centerX: ring.width / 2
                            centerY: ring.height / 2
                            radiusX: ring.radius
                            radiusY: ring.radius
                            startAngle: -90
                            sweepAngle: ring.sweep
                        }
                    }
                }

                ColumnLayout {
                    anchors.centerIn: parent
                    spacing: 2

                    Label {
                        objectName: "timeLabel"
                        Layout.alignment: Qt.AlignHCenter
                        // The language is read so the binding re-renders on a switch.
                        text: translator.language ? win.formatTime(backend.remainingSeconds) : ""
                        font.pixelSize: 84
                        font.bold: true
                        color: theme.foreground
                    }

                    Label {
                        objectName: "statusLabel"
                        Layout.alignment: Qt.AlignHCenter
                        text: backend.running ? qsTr("Running")
                              : backend.progress > 0 ? qsTr("Paused")
                                                     : qsTr("Ready")
                        font.pixelSize: 18
                        color: theme.colors.muted || theme.foreground
                    }
                }

                // Clicking the dial starts or pauses the timer, like the main button.
                MouseArea {
                    objectName: "dial"
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: backend.primaryAction()
                }
            }

            RowLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 12

                Button {
                    id: toggleButton
                    objectName: "toggleButton"
                    Layout.preferredWidth: 156
                    Layout.preferredHeight: 52
                    text: backend.running ? qsTr("Pause") : qsTr("Start")
                    font.pixelSize: 18
                    highlighted: true
                    // Material.roundedScale isn't inherited, and takes a binding,
                    // not a literal number.
                    Material.roundedScale: theme.radius
                    focusPolicy: Qt.NoFocus
                    onClicked: backend.primaryAction()
                    // A highlighted button colors its caption by Material's own
                    // rule, not Material.foreground, so it can't read on every accent.
                    contentItem: Label {
                        text: toggleButton.text
                        font: toggleButton.font
                        color: theme.accentForeground
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Button {
                    objectName: "skipButton"
                    Layout.preferredHeight: 52
                    text: qsTr("Skip")
                    font.pixelSize: 18
                    flat: true
                    Material.roundedScale: theme.radius
                    focusPolicy: Qt.NoFocus
                    onClicked: backend.skip()
                }

                Button {
                    objectName: "resetButton"
                    Layout.preferredHeight: 52
                    text: qsTr("Reset")
                    font.pixelSize: 18
                    flat: true
                    Material.roundedScale: theme.radius
                    focusPolicy: Qt.NoFocus
                    onClicked: backend.reset()
                }
            }

            ColumnLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 8

                RowLayout {
                    Layout.alignment: Qt.AlignHCenter
                    spacing: 12

                    Repeater {
                        model: backend.cycleLength
                        delegate: Rectangle {
                            required property int index
                            width: 12
                            height: 12
                            radius: 6
                            color: index < backend.completed ? theme.accent : "transparent"
                            border.width: index < backend.completed ? 0 : 1
                            border.color: theme.colors.muted || theme.foreground
                        }
                    }
                }

                Label {
                    objectName: "cycleLabel"
                    Layout.alignment: Qt.AlignHCenter
                    text: translator.language
                          ? qsTr("%1 of %2 done")
                            .arg(backend.completed.toLocaleString(Qt.locale(), 'd', 0))
                            .arg(backend.cycleLength.toLocaleString(Qt.locale(), 'd', 0))
                          : ""
                    font.pixelSize: 16
                    color: theme.colors.muted || theme.foreground
                }
            }

            Label {
                objectName: "notificationProblem"
                Layout.alignment: Qt.AlignHCenter
                Layout.fillWidth: true
                visible: backend.notificationProblem !== ""
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.Wrap
                font.pixelSize: 16
                color: theme.colors.red || theme.foreground
                text: backend.notificationProblem === "missing"
                      ? qsTr("Desktop notifications are unavailable: notify-send was not found.")
                      : qsTr("A desktop notification could not be sent.")
            }
        }
    }

    Popup {
        id: help
        objectName: "help"
        anchors.centerIn: Overlay.overlay
        modal: true
        focus: true
        padding: 28
        background: Rectangle {
            color: theme.background
            border.color: theme.colors.selection
            radius: theme.radius
        }

        ColumnLayout {
            spacing: 14
            // A popup is not an Item and doesn't inherit the window's
            // mirroring, so its content opts in.
            LayoutMirroring.enabled: win.rightToLeft
            LayoutMirroring.childrenInherit: true

            Label {
                Layout.alignment: Qt.AlignHCenter
                text: qsTr("Shortcuts")
                font.pixelSize: 24
                font.bold: true
            }

            Repeater {
                model: [
                    { keys: "Space", action: qsTr("Start or pause the timer") },
                    { keys: "S", action: qsTr("Skip to the next phase") },
                    { keys: "R", action: qsTr("Reset the current phase") },
                    { keys: "?", action: qsTr("Show or hide the shortcuts") },
                    { keys: "Q", action: qsTr("Quit") }
                ]
                delegate: RowLayout {
                    required property var modelData
                    spacing: 24

                    Label {
                        Layout.preferredWidth: 96
                        text: modelData.keys
                        color: theme.accent
                        font.pixelSize: 18
                        font.bold: true
                    }
                    Label {
                        text: modelData.action
                        font.pixelSize: 18
                    }
                }
            }
        }
    }
}
