import QtQuick 2.0
import Sailfish.Silica 1.0
import ".."

// Asks the system to remove the notivox package. The system's own
// installation handler does the removal, as for an app of the app grid.
Dialog {
    id: dialog
    property bool keep: false

    onAccepted: NV.py.call("notivox_ui.uninstall", [keep])

    Column {
        width: parent.width
        DialogHeader {
            acceptText: NV.t("Désinstaller", "Uninstall")
            title: NV.t("Désinstaller Notivox ?", "Uninstall Notivox?")
        }
        Label {
            x: Theme.horizontalPageMargin
            width: parent.width - 2 * x
            wrapMode: Text.Wrap
            color: Theme.highlightColor
            text: NV.t("Le service s'arrête et cette page disparaît des Paramètres. Les copies du carnet d'adresses, des notifications et de l'agenda faites par Notivox sont effacées.",
                       "The service stops and this page leaves Settings. The copies of the address book, notifications and calendar made by Notivox are erased.")
        }
        TextSwitch {
            text: NV.t("Garder les voix et les réglages", "Keep the voices and settings")
            description: NV.t("Pour une réinstallation plus tard, sans retélécharger les voix. Sinon, tout est effacé.",
                              "For a later reinstallation, without downloading the voices again. Otherwise everything is erased.")
            checked: dialog.keep
            onCheckedChanged: dialog.keep = checked
        }
    }
}
