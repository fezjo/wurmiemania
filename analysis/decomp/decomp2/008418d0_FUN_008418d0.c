// 008418d0 FUN_008418d0 size=99

void FUN_008418d0(int *param_1,short param_2)

{
  int *piVar1;
  undefined2 uVar3;
  uint uVar2;
  undefined2 extraout_var;
  undefined4 uVar4;
  
  piVar1 = FUN_008509e8(param_1);
  if (piVar1 == (int *)0x0) {
    return;
  }
  uVar3 = (undefined2)((uint)piVar1 >> 0x10);
  if (param_2 != 9) {
    if (param_2 == 0x12) {
      uVar4 = 0;
      uVar2 = FUN_00807604(CONCAT22(uVar3,2),CONCAT22(extraout_var,2));
      FUN_0083b254((int)piVar1,0x127,uVar2,uVar4);
      return;
    }
    if (3 < (ushort)(param_2 - 0x25U)) {
      return;
    }
  }
  uVar4 = 0;
  uVar2 = FUN_00807604(CONCAT22(uVar3,2),CONCAT22(extraout_var,1));
  FUN_0083b254((int)piVar1,0x127,uVar2,uVar4);
  return;
}

