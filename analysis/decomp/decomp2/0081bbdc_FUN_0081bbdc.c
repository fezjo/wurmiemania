// 0081bbdc FUN_0081bbdc size=80

void FUN_0081bbdc(int param_1,int *param_2)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_1c;
  undefined1 *puStackY_18;
  
  puStackY_18 = (undefined1 *)0x81bbf8;
  piVar1 = FUN_0081c5b4((int *)PTR_PTR_00817720,'\x01',param_1,0x1000);
  puStackY_18 = &LAB_0081bc2c;
  uStackY_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_1c;
  FUN_0081e5e8(piVar1,param_2);
  *in_FS_OFFSET = uStackY_1c;
  puStackY_18 = (undefined1 *)0x81bc2b;
  FUN_00803b84(piVar1);
  return;
}

