import QtQuick
import QtQuick.Layouts

Item {
    id: root
    required property int tileSize
    required property string tileSprite
    required property string tileClickingSprite
    required property string tileHoverSprite
    required property string moveIndicatorSprite
    required property string tileClickedSprite

    //Associated values
    //I probably should've wrapped this in an object, it works so I'm not going to refactor
    property bool pieceAlreadySelected: false
    //Rust-style enums would be nice here, a -1 means no index selected
    property int tileIndexSelected: -1

    property var validMoveIndices: null

    Rectangle {
        id: board
        width: root.tileSize * 7
        height: root.tileSize * 7
        anchors.centerIn: parent
        color: "white"

        GridLayout {
            id: grid
            anchors.fill: parent
            rows: 7
            columns: 7
            rowSpacing: 0
            columnSpacing: 0

            Repeater {
                id: repeater
                model: 49

                Rectangle {
                    id: tile
                    width: root.tileSize - tileSize / 15
                    height: root.tileSize - tileSize / 15

                    //Use getIndex() to get index from bottom-right to top-left
                    function getIndex() {
                        return 48 - index
                    }

                    MouseArea {
                        anchors.fill: parent

                        hoverEnabled: true
                        id: hitbox
                        onClicked: {
                            console.log("Square index: " + getIndex())
                            if (!root.pieceAlreadySelected) {
                                root.pieceAlreadySelected = true
                                root.tileIndexSelected = getIndex()
                                const bitboard = ControlledBoard.getMoveBitboardAtPos(getIndex());
                                LOGGER.printBitboard(bitboard)
                                root.validMoveIndices = root.bitboardToIndicesSet(bitboard)
                            } else {
                                const moveDestination = getIndex()
                                const moveOrigin = root.tileIndexSelected
                                //There's already a piece highlighted, need to validate whether clickPos is a valid move
                                if (root.validMoveIndices != null && root.validMoveIndices.has(moveDestination)) {
                                    ControlledBoard.makeMove(moveOrigin, moveDestination)
                                    console.log('Made move')

                                    //Resets piece moving information to default state
                                    root.pieceAlreadySelected = false
                                    root.tileIndexSelected = -1
                                    root.validMoveIndices = null
                                } else {
                                    //Deselects piece? Probably change this functionality/feature later
                                    root.pieceAlreadySelected = false
                                    root.tileIndexSelected = -1
                                    root.validMoveIndices = null
                                }
                            }
                        }

                        Image {
                            id: tileImage
                            anchors.fill: parent
                            smooth: false

                            source: if (root.pieceAlreadySelected && getIndex() === root.tileIndexSelected) {
                                        return root.tileClickedSprite
                                    } else if (hitbox.containsPress) {
                                        return root.tileClickingSprite
                                    } else if (hitbox.containsMouse) {
                                        return root.tileHoverSprite
                                    } else {
                                        return root.tileSprite
                                    }
                        }

                        Image {
                            id: pieceImage
                            anchors.centerIn: parent
                            width: root.tileSize - tileSize / 4
                            height: root.tileSize - tileSize / 4

                            smooth: false
                            source: root.getPiece(getIndex())

                            Component.onCompleted: {
                                ControlledBoard.boardChanged.connect(function() {
                                    source = root.getPiece(getIndex())
                                })
                            }
                        }

                        Image {
                            id: moveDot
                            anchors.fill: parent
                            smooth: false
                            source: root.moveIndicatorSprite

                            //Not null check just for safety
                            visible: root.validMoveIndices != null
                                     && root.pieceAlreadySelected
                                     && root.validMoveIndices.has(getIndex())
                        }
                    }
                }
            }
        }
    }

    //Most returns from c++ logic will be in the form of full bitboards
    //All frontend logic is done with indices, ex. move bitboards -> set of indices to show move dot
    //Don't we love Javascript
    function bitboardToIndicesSet(bitboard) {
        const set = new Set();

        //Bitboards are 7x7, 49 bits
        for (let i = 0; i < 49; i++) {
            //const bit = (bitboard >> i) & 1;
            const bit = UTIL.getBit(bitboard, i);

            if (bit > 0) {
                set.add(i);
            }
        }
        set.forEach(s => console.log(s));
        return set;
    }

    function getPiece(index) {
        const str = ControlledBoard.getPieceResource(index)
        if (str === '') {
            return ''
        } else {
            return expandPath(str)
        }
    }

    //c++ returns just the piece name
    function expandPath(str) {
        return 'assets/images/' + str + '.png'
    }
}
