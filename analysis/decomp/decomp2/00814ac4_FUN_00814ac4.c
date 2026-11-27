// 00814ac4 FUN_00814ac4 size=294

void FUN_00814ac4(uint param_1,int *param_2)

{
  int iVar1;
  ushort uVar3;
  ushort uVar2;
  undefined4 *in_FS_OFFSET;
  byte *pbVar4;
  undefined4 uStack_224;
  undefined1 *puStack_220;
  undefined1 *puStack_21c;
  undefined4 *local_20c;
  byte local_208 [256];
  byte local_108 [256];
  undefined4 local_8;
  
  puStack_21c = local_108 + 0x104;
  local_20c = (undefined4 *)0x0;
  puStack_220 = &LAB_00814bea;
  uStack_224 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_224;
  uVar3 = (ushort)param_1;
  uVar2 = uVar3 & 0xfff;
  if (uVar2 < 0x15) {
    puStack_21c = local_108 + 0x104;
    FUN_00804988(param_2,(undefined4 *)(&PTR_s_Empty_008c2418)[uVar2]);
  }
  else if (uVar3 == 0x100) {
    puStack_21c = local_108 + 0x104;
    FUN_00804988(param_2,(undefined4 *)"String");
  }
  else if (uVar3 == 0x101) {
    puStack_21c = local_108 + 0x104;
    FUN_00804988(param_2,(undefined4 *)&DAT_00814c10);
  }
  else {
    iVar1 = FUN_00815094(param_1,&local_8);
    if ((char)iVar1 == '\0') {
      FUN_00808d1c((uint)uVar2,4,(int *)&local_20c);
      FUN_00804c40(param_2,*(undefined4 **)PTR_PTR_008c4050,local_20c);
    }
    else {
      pbVar4 = local_108;
      FUN_00803ad4(*local_8,local_208);
      FUN_008028e0(local_208,2,0x7fffffff,pbVar4);
      FUN_00804b98(param_2,local_108);
    }
  }
  if ((param_1 & 0x2000) != 0) {
    FUN_00804c40(param_2,(undefined4 *)"Array ",(undefined4 *)*param_2);
  }
  if ((param_1 & 0x4000) != 0) {
    FUN_00804c40(param_2,(undefined4 *)"ByRef ",(undefined4 *)*param_2);
  }
  *in_FS_OFFSET = uStack_224;
  puStack_21c = &LAB_00814bf1;
  puStack_220 = (undefined1 *)0x814be9;
  FUN_00804934((int *)&local_20c);
  return;
}

