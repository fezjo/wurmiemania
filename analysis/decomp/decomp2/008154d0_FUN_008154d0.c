// 008154d0 FUN_008154d0 size=190

void FUN_008154d0(char *param_1,uint param_2,int *param_3)

{
  int iVar1;
  undefined4 uVar2;
  byte *pbVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_1c = &LAB_0081558e;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (*param_1 == '\x01') {
    puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00808c08(param_2,param_3);
  }
  else {
    iVar1 = FUN_008154c4((int)param_1);
    iVar1 = FUN_008154c4(**(int **)(iVar1 + 9));
    if ((param_1 == PTR_DAT_00801000) || (*(int *)(iVar1 + 1) < 0)) {
      FUN_00804988(param_3,(undefined4 *)(&PTR_s_False_008c2480)[param_2 != 0]);
      uVar2 = FUN_008089d4(*(char **)PTR_PTR_008c4050,"0x");
      if ((char)uVar2 != '\0') {
        FUN_008088f4((byte *)*param_3,&local_8);
        FUN_00804988(param_3,local_8);
      }
    }
    else {
      pbVar3 = (byte *)(iVar1 + 0xd);
      for (; param_2 != 0; param_2 = param_2 - 1) {
        pbVar3 = pbVar3 + *pbVar3 + 1;
      }
      FUN_00804b98(param_3,pbVar3);
    }
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00815595;
  puStack_1c = (undefined1 *)0x81558d;
  FUN_00804934(&local_8);
  return;
}

