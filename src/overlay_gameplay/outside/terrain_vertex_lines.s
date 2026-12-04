glabel allocateTerrainVertexLines
.LterrainVertexLine:
    cache     0x0d, 0($a0)
    addiu     $a1, $a1, -1
    bnez      $a1, .LterrainVertexLine
     addiu    $a0, $a0, 16
    jr        $ra
     nop
