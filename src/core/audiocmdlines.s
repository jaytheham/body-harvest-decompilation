glabel AudioCmdCreateLines
    lui        $t0, %hi(audioCmdLimit)
    lw         $t0, %lo(audioCmdLimit)($t0)
    beqz       $t0, .LAudioCmdLinesDone
     li        $t1, -16
    addiu      $v0, $a0, 15
    and        $v0, $v0, $t1
    addu       $a1, $a0, $a1
    sltu       $at, $t0, $a1
    beqz       $at, .LAudioCmdLinesLoop
     nop
    move       $a1, $t0
  .LAudioCmdLinesLoop:
    and        $a1, $a1, $t1
  .LAudioCmdLinesNext:
    sltu       $at, $v0, $a1
    beqz       $at, .LAudioCmdLinesDone
     nop
    cache      0x0D, 0x0($v0)
    b          .LAudioCmdLinesNext
     addiu     $v0, $v0, 0x10
  .LAudioCmdLinesDone:
    jr         $ra
     nop
