// 008104f4 FUN_008104f4 size=68

int FUN_008104f4(undefined2 *param_1,ULONG *param_2)

{
  int iVar1;
  int *local_20;
  VARIANTARG local_1c;
  
  iVar1 = FUN_00815094(CONCAT22((short)((uint)param_1 >> 0x10),*param_1),&local_20);
  if ((char)iVar1 != '\0') {
    VariantInit(&local_1c);
    (**(code **)(*local_20 + 0x1c))(local_20,&local_1c,param_1,3);
    *param_2 = local_1c.n1.decVal.Hi32;
  }
  return iVar1;
}

