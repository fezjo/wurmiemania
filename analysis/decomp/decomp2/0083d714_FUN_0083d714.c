// 0083d714 FUN_0083d714 size=286

void FUN_0083d714(int *param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  HCURSOR pHVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_120;
  undefined1 *puStack_11c;
  undefined1 *puStack_118;
  byte local_108 [256];
  undefined4 local_8;
  
  puStack_118 = local_108 + 0x104;
  local_8 = (undefined *)0x0;
  puStack_11c = &LAB_0083d832;
  uStack_120 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_120;
  FUN_0080315c(param_2,0x8c,0);
  *param_2 = param_1[0x19];
  param_2[1] = 0x44000000;
  FUN_0083d6ac(param_1,(uint *)(param_2 + 2));
  if ((*(byte *)(param_1 + 0x14) & 1) != 0) {
    param_2[1] = param_2[1] | 0x2000000;
    param_2[2] = param_2[2] | 0x10000;
  }
  if ((*(byte *)(param_1 + 7) & 0x10) == 0) {
    cVar1 = (**(code **)(*param_1 + 0x50))();
    if (cVar1 == '\0') {
      param_2[1] = param_2[1] | 0x8000000;
    }
  }
  if ((char)param_1[0x69] != '\0') {
    param_2[1] = param_2[1] | 0x10000;
  }
  param_2[3] = param_1[0x10];
  param_2[4] = param_1[0x11];
  param_2[5] = param_1[0x12];
  param_2[6] = param_1[0x13];
  if ((int *)param_1[0xc] == (int *)0x0) {
    param_2[7] = param_1[100];
  }
  else {
    iVar2 = FUN_00840888((int *)param_1[0xc]);
    param_2[7] = iVar2;
  }
  param_2[9] = 0xb;
  param_2[10] = (int)DefWindowProcA;
  pHVar3 = LoadCursorA((HINSTANCE)0x0,&DAT_00007f00);
  param_2[0xf] = (int)pHVar3;
  param_2[0x10] = 0;
  param_2[0xd] = DAT_008c5664;
  FUN_00803ad4(*param_1,local_108);
  FUN_00804b98(&local_8,local_108);
  FUN_00809380((char *)(param_2 + 0x13),local_8);
  *in_FS_OFFSET = uStack_120;
  puStack_118 = &LAB_0083d839;
  puStack_11c = (undefined1 *)0x83d831;
  FUN_00804934(&local_8);
  return;
}

