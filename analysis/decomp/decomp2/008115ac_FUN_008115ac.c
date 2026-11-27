// 008115ac FUN_008115ac size=73

int FUN_008115ac(undefined2 *param_1,char *param_2)

{
  int iVar1;
  int *local_20;
  VARIANTARG local_1c;
  
  iVar1 = FUN_00815094(CONCAT22((short)((uint)param_1 >> 0x10),*param_1),&local_20);
  if ((char)iVar1 != '\0') {
    VariantInit(&local_1c);
    (**(code **)(*local_20 + 0x1c))(local_20,&local_1c,param_1,0xb);
    *param_2 = '\x01' - (local_1c.n1.n2.wReserved2 == 0);
  }
  return iVar1;
}

