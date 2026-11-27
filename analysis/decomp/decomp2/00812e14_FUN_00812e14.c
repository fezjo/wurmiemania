// 00812e14 FUN_00812e14 size=125

uint FUN_00812e14(undefined2 *param_1,int *param_2)

{
  VARIANTARG *pVVar1;
  uint uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_30;
  VARIANTARG *pVStackY_2c;
  VARIANTARG local_20;
  int *local_10;
  char local_9;
  int *local_8;
  
  if (param_2 != (int *)0x0) {
    *param_2 = 0;
  }
  local_8 = param_2;
  uVar2 = FUN_00815094(CONCAT22((short)((uint)param_2 >> 0x10),*param_1),&local_10);
  local_9 = (char)uVar2;
  if (local_9 == '\0') {
    return uVar2;
  }
  pVStackY_2c = (VARIANTARG *)0x812e48;
  VariantInit(&local_20);
  pVStackY_2c = (VARIANTARG *)&LAB_00812e89;
  uStackY_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_30;
  (**(code **)(*local_10 + 0x1c))(local_10,&local_20,param_1);
  FUN_00804988(local_8,(undefined4 *)local_20.n1._8_4_);
  pVVar1 = pVStackY_2c;
  *in_FS_OFFSET = 0x100;
  pVStackY_2c = (VARIANTARG *)0x812e90;
  uStackY_30 = 0x812e88;
  uVar2 = FUN_0080fb80(&local_20,0x100,pVVar1);
  return uVar2;
}

