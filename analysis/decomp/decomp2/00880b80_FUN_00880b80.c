// 00880b80 FUN_00880b80 size=160

int * FUN_00880b80(int *param_1,char param_2,int *param_3)

{
  int *piVar1;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  char extraout_DL;
  char cVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe0;
  undefined4 in_stack_ffffffe4;
  
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe0,in_stack_ffffffe4);
    param_3 = extraout_ECX;
    cVar2 = extraout_DL;
  }
  FUN_00821a8c(param_1,'\0',param_3);
  piVar1 = FUN_0087f454((int *)PTR_PTR_0087a8d4,'\x01',param_1);
  param_1[0xd] = (int)piVar1;
  (**(code **)(*piVar1 + 0x18))(piVar1,"ObjectRoot");
  piVar1 = FUN_0087f454((int *)PTR_PTR_0087a8d4,'\x01',param_1);
  param_1[0xe] = (int)piVar1;
  (**(code **)(*piVar1 + 0x18))(piVar1,"CameraRoot");
  piVar1 = FUN_00868be4((int *)PTR_PTR_00867fd4,'\x01',extraout_ECX_00);
  param_1[0x10] = (int)piVar1;
  *(undefined1 *)(param_1 + 0x14) = 3;
  *(undefined1 *)((int)param_1 + 0x51) = 1;
  FUN_00868e0c(param_1[0x10],8);
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe0;
  }
  return param_1;
}

