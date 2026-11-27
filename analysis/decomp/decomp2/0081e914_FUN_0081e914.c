// 0081e914 FUN_0081e914 size=147

void FUN_0081e914(int param_1,int param_2)

{
  char *pcVar1;
  uint uVar2;
  int iVar3;
  uint extraout_ECX;
  uint extraout_ECX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  byte *local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (byte *)0x0;
  puStack_20 = &LAB_0081e9be;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  puStack_2c = &LAB_0081e991;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_8 = param_1;
  uVar2 = FUN_0081ebd0(param_1,param_2,0);
  if ((char)uVar2 != '\v') {
    FUN_0081cc6c();
  }
  iVar3 = FUN_008154c4(param_2);
  pcVar1 = (char *)**(undefined4 **)(iVar3 + 1);
  uVar2 = extraout_ECX;
  while (FUN_0081e9f4(local_8,(int *)&local_c,uVar2), local_c != (byte *)0x0) {
    FUN_0081cca4(pcVar1,local_c);
    uVar2 = extraout_ECX_00;
  }
  *in_FS_OFFSET = uStack_30;
  *in_FS_OFFSET = local_24;
  puStack_1c = &LAB_0081e9c5;
  puStack_20 = (undefined1 *)0x81e9bd;
  FUN_00804934((int *)&local_c);
  return;
}

