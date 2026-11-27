// 0081af34 FUN_0081af34 size=75

void FUN_0081af34(int *param_1,undefined *param_2)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_18;
  undefined1 *puStackY_14;
  
  puStackY_14 = (undefined1 *)0x81af4e;
  piVar1 = FUN_0081bed0((int *)PTR_PTR_00817258,'\x01',param_2,0xffff);
  puStackY_14 = &LAB_0081af7f;
  uStackY_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_18;
  (**(code **)(*param_1 + 0x78))(param_1,piVar1);
  *in_FS_OFFSET = uStackY_18;
  puStackY_14 = (undefined1 *)0x81af7e;
  FUN_00803b84(piVar1);
  return;
}

