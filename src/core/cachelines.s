glabel CacheCreateLines
    addu       $a1, $a0, $a1
    addiu      $a0, $a0, 15
    li         $t1, -16
    and        $a0, $a0, $t1
    and        $a1, $a1, $t1
  .LCacheCreateLinesNext:
    sltu       $at, $a0, $a1
    beqz       $at, .LCacheCreateLinesDone
     nop
    cache      0x0D, 0x0($a0)
    b          .LCacheCreateLinesNext
     addiu     $a0, $a0, 0x10
  .LCacheCreateLinesDone:
    jr         $ra
     nop

glabel CacheZeroLines
    addu       $a1, $a0, $a1
  .LCacheZeroLinesNext:
    cache      0x0D, 0x0($a0)
    sw         $zero, 0x0($a0)
    sw         $zero, 0x4($a0)
    sw         $zero, 0x8($a0)
    addiu      $a0, $a0, 0x10
    bne        $a0, $a1, .LCacheZeroLinesNext
     sw        $zero, -0x4($a0)
    jr         $ra
     nop
