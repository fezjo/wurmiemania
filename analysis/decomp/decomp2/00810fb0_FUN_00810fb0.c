// 00810fb0 FUN_00810fb0 size=75

int FUN_00810fb0(undefined2 *param_1,ULONG *param_2)

{
  int iVar1;
  int *local_20;
  VARIANTARG local_1c;
  
  iVar1 = FUN_00815094(CONCAT22((short)((uint)param_1 >> 0x10),*param_1),&local_20);
  if ((char)iVar1 != '\0') {
    VariantInit(&local_1c);
    (**(code **)(*local_20 + 0x1c))(local_20,&local_1c,param_1,0x14);
    *param_2 = local_1c.n1.decVal.Hi32;
    param_2[1] = local_1c.n1._8_4_;
  }
  return iVar1;
}

