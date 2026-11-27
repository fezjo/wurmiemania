// 00856fd0 FUN_00856fd0 size=342

int * FUN_00856fd0(int *param_1,char param_2,int *param_3)

{
  undefined *puVar1;
  HKL pHVar2;
  int iVar3;
  HDC hdc;
  int *piVar4;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  char extraout_DL;
  char cVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe0;
  undefined4 in_stack_ffffffe4;
  
  cVar5 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe0,in_stack_ffffffe4);
    param_3 = extraout_ECX;
    cVar5 = extraout_DL;
  }
  FUN_00821a8c(param_1,'\0',param_3);
  puVar1 = PTR_DAT_008c3c40;
  *(int **)(PTR_DAT_008c3c40 + 4) = param_1;
  *(undefined1 **)puVar1 = &LAB_00857374;
  puVar1 = PTR_DAT_008c3c4c;
  *(int **)(PTR_DAT_008c3c4c + 4) = param_1;
  *(undefined1 **)puVar1 = &LAB_00857380;
  FUN_0085738c((int)param_1);
  pHVar2 = GetKeyboardLayout(0);
  param_1[0xf] = (int)pHVar2;
  iVar3 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_00);
  param_1[0x13] = iVar3;
  iVar3 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_01);
  param_1[0x14] = iVar3;
  iVar3 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_02);
  param_1[0x15] = iVar3;
  iVar3 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_03);
  param_1[0x16] = iVar3;
  iVar3 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_04);
  param_1[0x1f] = iVar3;
  hdc = GetDC((HWND)0x0);
  iVar3 = GetDeviceCaps(hdc,0x5a);
  param_1[0x10] = iVar3;
  ReleaseDC((HWND)0x0,hdc);
  (**(code **)PTR_DAT_008c3e04)();
  piVar4 = FUN_00824c74((int *)PTR_PTR_00823500,'\x01',extraout_ECX_05);
  param_1[0x21] = (int)piVar4;
  piVar4 = FUN_00824c74((int *)PTR_PTR_00823500,'\x01',extraout_ECX_06);
  param_1[0x22] = (int)piVar4;
  piVar4 = FUN_00824c74((int *)PTR_PTR_00823500,'\x01',extraout_ECX_07);
  param_1[0x20] = (int)piVar4;
  FUN_008577ac((int)param_1);
  iVar3 = param_1[0x21];
  *(int **)(iVar3 + 0xc) = param_1;
  *(undefined1 **)(iVar3 + 8) = &LAB_00857688;
  iVar3 = param_1[0x22];
  *(int **)(iVar3 + 0xc) = param_1;
  *(undefined1 **)(iVar3 + 8) = &LAB_00857688;
  iVar3 = param_1[0x20];
  *(int **)(iVar3 + 0xc) = param_1;
  *(undefined1 **)(iVar3 + 8) = &LAB_00857688;
  if (cVar5 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = 0;
  }
  return param_1;
}

