// 00859a2c FUN_00859a2c size=187

void FUN_00859a2c(int param_1,int param_2)

{
  char *pcVar1;
  LPCSTR pCVar2;
  LPCSTR pCVar3;
  UINT *in_FS_OFFSET;
  undefined1 uVar4;
  undefined1 uVar5;
  UINT UVar6;
  UINT UStack_120;
  undefined1 *puStack_11c;
  undefined1 *puStack_118;
  undefined *local_10c;
  byte local_108 [256];
  undefined4 local_8;
  
  puStack_118 = local_108 + 0x104;
  local_10c = (undefined *)0x0;
  local_8 = (undefined *)0x0;
  puStack_11c = &LAB_00859ae7;
  UStack_120 = *in_FS_OFFSET;
  *in_FS_OFFSET = (UINT)&UStack_120;
  FUN_008049cc(&local_8,*(int *)(param_2 + 4));
  uVar4 = 0;
  uVar5 = local_8 == (undefined *)0x0;
  if (!(bool)uVar5) {
    pcVar1 = FUN_00809138(local_8);
    FUN_00803678((char *)local_108,pcVar1);
    FUN_00803068(local_108,&DAT_00859af4);
    if (!(bool)uVar4 && !(bool)uVar5) {
      FUN_00804bfc(&local_8,(undefined4 *)&LAB_00859b00);
    }
  }
  UVar6 = 0x10;
  FUN_00859248(param_1,(int *)&local_10c);
  pCVar2 = FUN_00804df4(local_10c);
  pCVar3 = FUN_00804df4(local_8);
  FUN_008598c4(param_1,pCVar3,pCVar2,UVar6);
  *in_FS_OFFSET = UVar6;
  puStack_11c = &LAB_00859aee;
  UStack_120 = 0x859ade;
  FUN_00804934((int *)&local_10c);
  UStack_120 = 0x859ae6;
  FUN_00804934(&local_8);
  return;
}

