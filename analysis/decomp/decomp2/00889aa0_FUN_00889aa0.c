// 00889aa0 FUN_00889aa0 size=169

int * FUN_00889aa0(int *param_1,char param_2,int *param_3)

{
  int iVar1;
  int *piVar2;
  int *extraout_ECX;
  char extraout_DL;
  char cVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  byte bVar5;
  undefined4 in_stack_ffffffdc;
  undefined4 in_stack_ffffffe0;
  
  bVar5 = 0;
  cVar3 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffdc,in_stack_ffffffe0);
    param_3 = extraout_ECX;
    cVar3 = extraout_DL;
  }
  FUN_00889630(param_1,'\0',param_3);
  piVar2 = FUN_00889a2c((int *)PTR_LAB_00886d00,'\x01',(int)param_1);
  param_1[0x2a] = (int)piVar2;
  piVar2 = FUN_0087406c((int *)PTR_PTR_00872224,'\x01',(int)param_1);
  param_1[0x2c] = (int)piVar2;
  FUN_0087413c((int)piVar2,(undefined4 *)PTR_DAT_008c3b48);
  iVar1 = param_1[0x2c];
  *(int **)(iVar1 + 0x14) = param_1;
  *(undefined1 **)(iVar1 + 0x10) = &LAB_00889bc8;
  piVar4 = param_1 + (uint)bVar5 * -2 + 0x2f;
  piVar2 = (int *)(PTR_DAT_008c3b48 + (uint)bVar5 * -8 + 4);
  param_1[0x2e] = *(int *)PTR_DAT_008c3b48;
  *piVar4 = *piVar2;
  piVar4[(uint)bVar5 * -2 + 1] = piVar2[(uint)bVar5 * -2 + 1];
  (piVar4 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
       (piVar2 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1];
  *(undefined1 *)(param_1 + 0x2b) = 1;
  param_1[0x2d] = 0x3f800000;
  if (cVar3 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffdc;
  }
  return param_1;
}

