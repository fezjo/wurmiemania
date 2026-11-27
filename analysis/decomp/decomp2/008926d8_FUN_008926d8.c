// 008926d8 FUN_008926d8 size=189

void FUN_008926d8(int *param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  cVar1 = (char)param_2;
  if (((*(byte *)(param_1 + 7) & 0x10) == 0) && ((*(byte *)(param_1 + 7) & 1) == 0)) {
    if ((char)param_1[0xc] != cVar1) {
      if (cVar1 == '\0') {
        puStack_18 = &LAB_00892790;
        uStack_1c = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_1c;
        FUN_00892c54((int)param_1);
        FUN_00803d80(param_1,extraout_EDX_00,extraout_ECX_00);
        *in_FS_OFFSET = uStack_1c;
        *(undefined1 *)(param_1 + 0xc) = 0;
        DAT_008c8794 = (int *)0x0;
        return;
      }
      if (DAT_008c8794 != (int *)0x0) {
        puStack_14 = (undefined1 *)0x89272f;
        FUN_008926d8(DAT_008c8794,0,param_3);
        param_3 = extraout_ECX;
        param_2 = extraout_EDX;
      }
      puStack_14 = (undefined1 *)0x89273b;
      cVar1 = FUN_00803d80(param_1,param_2,param_3);
      if (cVar1 != '\0') {
        *(undefined1 *)(param_1 + 0xc) = 1;
        DAT_008c8794 = param_1;
      }
    }
  }
  else {
    *(char *)(param_1 + 0xc) = cVar1;
  }
  return;
}

