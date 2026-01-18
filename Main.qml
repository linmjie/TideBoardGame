import QtQuick
import QtQuick.Window
import QtQuick.Layouts
import QtQuick.Controls

Window {
    id: main
    width: 1000
    height: 1000
    visible: true
    color: "white"
    title: qsTr("Chess Lite")

    Board {
        anchors.centerIn: parent
        tileSize: 100
        tileSprite: expandPath('tile')
        tileClickingSprite: expandPath('tile_clicking')
        tileHoverSprite: expandPath('tile_select')
        moveIndicatorSprite: expandPath('move_dot')
        tileClickedSprite: expandPath('tile_clicked')
    }

    function randomPiece(noneChance) {
        if (Math.random() < noneChance) {
            return expandPath('')
        } else {
            const pieces = ['pawn', 'knight', 'rook', 'officer', 'general']
            const sides = ['white_', 'black_']

            const sidedPiece = getRandom(sides) + getRandom(pieces)
            return expandPath(sidedPiece)
        }
    }

    function expandPath(str) {
        return 'assets/images/' + str + '.png'
    }

    function getRandom(list) {
        return list[Math.floor(Math.random() * list.length)]
    }
}
