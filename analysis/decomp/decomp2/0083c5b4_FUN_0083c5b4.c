// 0083c5b4 FUN_0083c5b4 size=248

void FUN_0083c5b4(int *param_1,char param_2,int *param_3)

{
  undefined1 *puVar1;
  int *piVar2;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined1 extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_30;
  undefined1 *puStackY_2c;
  undefined1 *puStackY_28;
  undefined4 in_stack_ffffffdc;
  undefined4 in_stack_ffffffe0;
  undefined4 *local_c;
  undefined1 local_5;
  
  local_c = (undefined4 *)0x0;
  local_5 = 0;
  if (param_2 != '\0') {
    puStackY_28 = (undefined1 *)0x83c5cd;
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffdc,in_stack_ffffffe0);
    param_3 = extraout_ECX;
    local_5 = extraout_DL;
  }
  puStackY_2c = &LAB_0083c6ac;
  uStackY_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_30;
  puStackY_28 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_008391bc(param_1,'\0',param_3);
  puVar1 = FUN_00822b1c();
  param_1[99] = (int)puVar1;
  piVar2 = FUN_0082546c((int *)PTR_PTR_0082377c,'\x01',extraout_ECX_00);
  param_1[0x5c] = (int)piVar2;
  FUN_00825614(piVar2,param_1[0x1c]);
  *(undefined1 *)((int)param_1 + 0x1a9) = 1;
  param_1[0x68] = -1;
  *(undefined1 *)(param_1 + 0x61) = 3;
  if (*(int *)(PTR_DAT_008c4104 + 4) == 0x11) {
    FUN_00804934(param_1 + 0x62);
  }
  else {
    FUN_0085766c(*(int *)PTR_DAT_008c40cc,(int *)&local_c,extraout_ECX_01);
    FUN_00804988(param_1 + 0x62,local_c);
  }
  *(undefined1 *)((int)param_1 + 0x1a7) = 0;
  *(undefined1 *)((int)param_1 + 0x162) = DAT_0083c6d4;
  *(undefined1 *)((int)param_1 + 0x163) = 2;
  *(undefined1 *)(param_1 + 0x59) = 1;
  param_1[0x5a] = 1;
  *(undefined1 *)(param_1 + 0x54) = 1;
  *in_FS_OFFSET = uStackY_30;
  puStackY_28 = &LAB_0083c6b3;
  puStackY_2c = (undefined1 *)0x83c6ab;
  FUN_00804934((int *)&local_c);
  return;
}

