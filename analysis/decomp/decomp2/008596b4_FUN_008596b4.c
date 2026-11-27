// 008596b4 FUN_008596b4 size=103

void FUN_008596b4(int param_1,int param_2,undefined4 *param_3)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)0x8596c7;
  piVar1 = (int *)(**(code **)(param_2 + -0xc))();
  *param_3 = piVar1;
  puStack_1c = &LAB_008596f2;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*piVar1 + 0x2c))(piVar1,0xffffffff,param_1);
  *in_FS_OFFSET = uStack_20;
  if (*(int *)(param_1 + 0x44) == 0) {
    puStack_18 = (undefined1 *)0x85971b;
    uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_0084f3b0);
    if ((char)uVar2 != '\0') {
      puStack_18 = (undefined1 *)0x859728;
      FUN_00840864(piVar1);
      *(int **)(param_1 + 0x44) = piVar1;
    }
  }
  return;
}

