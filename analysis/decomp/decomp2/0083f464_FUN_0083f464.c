// 0083f464 FUN_0083f464 size=168

void FUN_0083f464(int *param_1,char param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (int *)0x0;
  puStack_1c = &LAB_0083f50c;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if ((param_2 != (char)param_1[0x6a]) &&
     (*(char *)(param_1 + 0x6a) = param_2, (*(byte *)(param_1 + 7) & 0x10) == 0)) {
    FUN_00837d68((int)param_1,param_2,param_3);
    if (param_2 == '\0') {
      FUN_00803b84((int *)param_1[0x5e]);
      param_1[0x5e] = 0;
      FUN_008062d4(param_1 + 0x5f);
    }
    else {
      uVar2 = extraout_ECX;
      if (param_1[0x5e] == 0) {
        iVar1 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX);
        param_1[0x5e] = iVar1;
        uVar2 = extraout_ECX_00;
      }
      FUN_00803d80(param_1,&local_8,uVar2);
      FUN_008062ec(param_1 + 0x5f,local_8);
    }
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0083f513;
  puStack_1c = (undefined1 *)0x83f50b;
  FUN_008062d4(&local_8);
  return;
}

