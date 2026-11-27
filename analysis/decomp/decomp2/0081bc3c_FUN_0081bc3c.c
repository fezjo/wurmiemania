// 0081bc3c FUN_0081bc3c size=80

void FUN_0081bc3c(int param_1,int *param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_1c;
  undefined1 *puStackY_18;
  
  puStackY_18 = (undefined1 *)0x81bc59;
  piVar1 = FUN_0081c5b4((int *)PTR_PTR_008177b0,'\x01',param_1,0x1000);
  puStackY_18 = &LAB_0081bc8c;
  uStackY_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_1c;
  FUN_0081fd7c((int)piVar1,param_2,param_3);
  *in_FS_OFFSET = uStackY_1c;
  puStackY_18 = (undefined1 *)0x81bc8b;
  FUN_00803b84(piVar1);
  return;
}

