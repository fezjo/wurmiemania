// 008921fc FUN_008921fc size=222

void FUN_008921fc(int param_1,int param_2,uint param_3)

{
  bool bVar1;
  int iVar2;
  uint extraout_ECX;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  uint extraout_ECX_02;
  uint extraout_ECX_03;
  uint extraout_ECX_04;
  uint extraout_ECX_05;
  uint extraout_ECX_06;
  uint extraout_ECX_07;
  uint extraout_ECX_08;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  undefined4 extraout_EDX_06;
  undefined4 extraout_EDX_07;
  undefined4 extraout_EDX_08;
  undefined4 *in_FS_OFFSET;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  float10 in_ST5;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  local_c = (undefined4 *)0x0;
  puStack_1c = &LAB_008922da;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_0081dce0(param_2,param_2,param_3);
  iVar2 = FUN_0081dce0(param_2,extraout_EDX,extraout_ECX);
  *(int *)(param_1 + 0x10) = iVar2;
  FUN_0081dac4(param_2,extraout_EDX_00,extraout_ECX_00);
  *(float *)(param_1 + 0x18) = (float)in_ST0;
  FUN_0081dac4(param_2,extraout_EDX_01,extraout_ECX_01);
  *(float *)(param_1 + 0x1c) = (float)in_ST1;
  FUN_0081dac4(param_2,extraout_EDX_02,extraout_ECX_02);
  *(float *)(param_1 + 0x20) = (float)in_ST2;
  FUN_0081dac4(param_2,extraout_EDX_03,extraout_ECX_03);
  *(float *)(param_1 + 0x24) = (float)in_ST3;
  FUN_0081dac4(param_2,extraout_EDX_04,extraout_ECX_04);
  *(float *)(param_1 + 0x28) = (float)in_ST4;
  FUN_0081dac4(param_2,extraout_EDX_05,extraout_ECX_05);
  *(float *)(param_1 + 0x2c) = (float)in_ST5;
  FUN_0081ea30(param_2,&local_8);
  FUN_00804988((int *)(param_1 + 0x30),local_8);
  *(undefined4 *)(param_1 + 0x34) = 0;
  FUN_0081ea30(param_2,(int *)&local_c);
  FUN_00804988((int *)(param_1 + 0x38),local_c);
  bVar1 = FUN_0081d21c(param_2,extraout_EDX_06,extraout_ECX_06);
  *(bool *)(param_1 + 0x3c) = bVar1;
  bVar1 = FUN_0081d21c(param_2,extraout_EDX_07,extraout_ECX_07);
  *(bool *)(param_1 + 0x3d) = bVar1;
  *(undefined1 *)(param_1 + 0x3e) = DAT_008922e8;
  iVar2 = FUN_0081dce0(param_2,extraout_EDX_08,extraout_ECX_08);
  *(int *)(param_1 + 0x40) = iVar2;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_008922e1;
  puStack_1c = (undefined1 *)0x8922d9;
  FUN_00804958((int *)&local_c,2);
  return;
}

