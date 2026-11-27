// 0081f120 FUN_0081f120 size=351

void FUN_0081f120(undefined2 *param_1,undefined4 param_2,uint param_3,int param_4)

{
  char cVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_48;
  undefined1 *puStackY_44;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int *local_20;
  char *local_1c;
  int *local_18;
  uint local_14;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = (char *)0x0;
  local_20 = (int *)0x0;
  puStack_2c = &LAB_0081f2c9;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_34 = (undefined1 *)0x81f14c;
  FUN_0081ccf8(*(int *)(param_4 + -4),10,param_3);
  local_c = (int *)0x0;
  puStack_34 = (undefined1 *)0x81f15d;
  local_8 = (int *)FUN_00803b54((int *)PTR_PTR_00817348,'\x01',extraout_ECX);
  puStack_38 = &LAB_0081f2a4;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (int *)FUN_00803b54((int *)PTR_PTR_00817348,'\x01',extraout_ECX_00);
  FUN_0081d194(*(int *)(param_4 + -4),&local_14,4);
  puStackY_44 = (undefined1 *)local_14;
  uStackY_48 = 0x81f19e;
  FUN_0081b8d0(local_8);
  FUN_0081d194(*(int *)(param_4 + -4),(undefined4 *)local_8[1],local_14);
  puStackY_44 = (undefined1 *)0x81f1c6;
  local_10 = FUN_0081c5b4((int *)PTR_PTR_00817720,'\x01',(int)local_8,0x400);
  puStackY_44 = &LAB_0081f27f;
  uStackY_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_48;
  FUN_0081ea30((int)local_10,(int *)&local_1c);
  FUN_0081d194((int)local_10,&local_14,4);
  FUN_0081b8d0(local_c);
  FUN_0081d194((int)local_10,(undefined4 *)local_c[1],local_14);
  cVar1 = FUN_0081514c(local_1c,(int *)&local_18);
  if (cVar1 != '\0') {
    piVar2 = FUN_008062d4((int *)&local_20);
    cVar1 = FUN_0080decc(local_18,(int *)&DAT_0081f2d8,piVar2);
    if (cVar1 != '\0') goto LAB_0081f252;
  }
  piVar2 = FUN_0080c468((int *)PTR_DAT_00816608,'\x01',(undefined4 *)PTR_PTR_008c401c);
  FUN_00804350((int)piVar2);
LAB_0081f252:
  *param_1 = (short)local_18[1];
  (**(code **)(*local_20 + 0xc))(local_20,param_1,local_c);
  *in_FS_OFFSET = uStackY_48;
  puStackY_44 = (undefined1 *)0x81f27e;
  FUN_00803b84(local_10);
  return;
}

