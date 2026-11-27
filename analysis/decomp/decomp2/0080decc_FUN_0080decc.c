// 0080decc FUN_0080decc size=119

void FUN_0080decc(int *param_1,int *param_2,int *param_3)

{
  char cVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_1c = &LAB_0080df43;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (param_1 != (int *)0x0) {
    piVar2 = FUN_008062d4(&local_8);
    cVar1 = FUN_00803c38(param_1,(int *)&DAT_0080df54,piVar2);
    if ((cVar1 == '\0') || (uVar3 = FUN_0080dea8(local_8), (char)uVar3 == '\0')) {
      FUN_00803c38(param_1,param_2,param_3);
    }
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0080df4a;
  puStack_1c = (undefined1 *)0x80df42;
  FUN_008062d4(&local_8);
  return;
}

