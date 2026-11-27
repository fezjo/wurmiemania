// 0087c9c0 FUN_0087c9c0 size=248

int * FUN_0087c9c0(int *param_1,char param_2,int *param_3)

{
  int *piVar1;
  undefined4 *puVar2;
  int *extraout_ECX;
  int iVar3;
  char extraout_DL;
  char cVar4;
  undefined4 *puVar5;
  undefined4 *in_FS_OFFSET;
  byte bVar6;
  undefined4 in_stack_ffffffdc;
  undefined4 in_stack_ffffffe0;
  
  bVar6 = 0;
  cVar4 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffdc,in_stack_ffffffe0);
    param_3 = extraout_ECX;
    cVar4 = extraout_DL;
  }
  FUN_00821a8c(param_1,'\0',param_3);
  *(undefined1 *)(param_1 + 0xf) = DAT_0087cab8;
  *(undefined1 *)(param_1 + 0x15) = DAT_0087cabc;
  piVar1 = FUN_0086c9cc((int *)PTR_LAB_0086c418,'\x01',param_1,0,(undefined4 *)PTR_DAT_008c3f90);
  param_1[0x11] = (int)piVar1;
  piVar1 = FUN_0086c9cc((int *)PTR_LAB_0086c418,'\x01',param_1,1,(undefined4 *)PTR_DAT_008c3be4);
  param_1[0x1c] = (int)piVar1;
  piVar1 = FUN_0086c9cc((int *)PTR_LAB_0086c418,'\x01',param_1,1,(undefined4 *)PTR_DAT_008c3bf8);
  param_1[0x12] = (int)piVar1;
  piVar1 = FUN_0086c9cc((int *)PTR_LAB_0086c418,'\x01',param_1,1,(undefined4 *)PTR_DAT_008c3ccc);
  param_1[0x13] = (int)piVar1;
  piVar1 = FUN_0086c9cc((int *)PTR_LAB_0086c418,'\x01',param_1,1,(undefined4 *)PTR_DAT_008c3f3c);
  param_1[0x14] = (int)piVar1;
  puVar2 = (undefined4 *)FUN_0080273c(0x40);
  param_1[0xe] = (int)puVar2;
  puVar5 = (undefined4 *)PTR_DAT_008c3f8c;
  for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar2 = *puVar5;
    puVar5 = puVar5 + (uint)bVar6 * -2 + 1;
    puVar2 = puVar2 + (uint)bVar6 * -2 + 1;
  }
  *(undefined1 *)(param_1 + 0x19) = 1;
  *(undefined1 *)((int)param_1 + 0x75) = 0;
  *(undefined1 *)((int)param_1 + 0x76) = 0;
  if (cVar4 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffdc;
  }
  return param_1;
}

