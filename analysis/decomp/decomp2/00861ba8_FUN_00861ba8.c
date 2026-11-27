// 00861ba8 FUN_00861ba8 size=140

undefined4 FUN_00861ba8(void)

{
  float10 fVar1;
  float fVar2;
  undefined2 extraout_var;
  undefined4 uVar3;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined2 extraout_var_03;
  undefined2 extraout_var_04;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  float in_stack_00000004;
  
  fVar2 = -in_stack_00000004;
  FUN_008615b0();
  fVar1 = (float10)fVar2;
  uVar3 = CONCAT22(extraout_var,
                   (ushort)(in_ST0 < fVar1) << 8 | (ushort)(NAN(in_ST0) || NAN(fVar1)) << 10 |
                   (ushort)(in_ST0 == fVar1) << 0xe);
  if (in_ST0 < fVar1 == 0) {
    FUN_008615b0();
    fVar1 = (float10)fVar2;
    uVar3 = CONCAT22(extraout_var_00,
                     (ushort)(in_ST1 < fVar1) << 8 | (ushort)(NAN(in_ST1) || NAN(fVar1)) << 10 |
                     (ushort)(in_ST1 == fVar1) << 0xe);
    if (in_ST1 < fVar1 == 0) {
      FUN_008615b0();
      fVar1 = (float10)fVar2;
      uVar3 = CONCAT22(extraout_var_01,
                       (ushort)(in_ST2 < fVar1) << 8 | (ushort)(NAN(in_ST2) || NAN(fVar1)) << 10 |
                       (ushort)(in_ST2 == fVar1) << 0xe);
      if (in_ST2 < fVar1 == 0) {
        FUN_008615b0();
        fVar1 = (float10)fVar2;
        uVar3 = CONCAT22(extraout_var_02,
                         (ushort)(in_ST3 < fVar1) << 8 | (ushort)(NAN(in_ST3) || NAN(fVar1)) << 10 |
                         (ushort)(in_ST3 == fVar1) << 0xe);
        if (in_ST3 < fVar1 == 0) {
          FUN_008615b0();
          fVar1 = (float10)fVar2;
          uVar3 = CONCAT22(extraout_var_03,
                           (ushort)(in_ST4 < fVar1) << 8 | (ushort)(NAN(in_ST4) || NAN(fVar1)) << 10
                           | (ushort)(in_ST4 == fVar1) << 0xe);
          if (in_ST4 < fVar1 == 0) {
            FUN_008615b0();
            fVar1 = (float10)fVar2;
            uVar3 = CONCAT22(extraout_var_04,
                             (ushort)(in_ST5 < fVar1) << 8 |
                             (ushort)(NAN(in_ST5) || NAN(fVar1)) << 10 |
                             (ushort)(in_ST5 == fVar1) << 0xe);
            if (in_ST5 >= fVar1) {
              return 0;
            }
          }
        }
      }
    }
  }
  return CONCAT31((int3)((uint)uVar3 >> 8),1);
}

