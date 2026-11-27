// 0081ece0 FUN_0081ece0 size=310

void FUN_0081ece0(int param_1,undefined4 param_2,uint param_3)

{
  uint uVar1;
  uint extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  int local_c;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_14 = &LAB_0081ee6f;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  local_8 = param_1;
  uVar1 = FUN_0081ebd0(param_1,0,param_3);
  uVar1 = uVar1 & 0x7f;
  switch(uVar1) {
  case 1:
    FUN_0081ec2c(uVar1,extraout_EDX,extraout_ECX,(int)register0x00000010 + -4);
    break;
  case 2:
    FUN_0081f0d8(local_8,1);
    break;
  case 3:
    FUN_0081f0d8(local_8,2);
    break;
  case 4:
    FUN_0081f0d8(local_8,4);
    break;
  case 5:
    FUN_0081f0d8(local_8,10);
    break;
  case 6:
  case 7:
    FUN_0081e9f4(local_8,&local_c,extraout_ECX);
    break;
  case 10:
    FUN_0081ec54(1,extraout_EDX,extraout_ECX,(int)register0x00000010 + -4);
    break;
  case 0xb:
    FUN_0081ebe4(local_8,extraout_EDX,extraout_ECX);
    break;
  case 0xc:
    FUN_0081ec54(1,extraout_EDX,extraout_ECX,(int)register0x00000010 + -4);
    break;
  case 0xe:
    FUN_0081ec84(uVar1,extraout_EDX,extraout_ECX,(int)register0x00000010 + -4);
    break;
  case 0xf:
    FUN_0081f0d8(local_8,4);
    break;
  case 0x10:
    FUN_0081f0d8(local_8,8);
    break;
  case 0x11:
    FUN_0081f0d8(local_8,8);
    break;
  case 0x12:
    FUN_0081ec54(2,extraout_EDX,extraout_ECX,(int)register0x00000010 + -4);
    break;
  case 0x13:
    FUN_0081f0d8(local_8,8);
    break;
  case 0x14:
    FUN_0081ec54(1,extraout_EDX,extraout_ECX,(int)register0x00000010 + -4);
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0081ee76;
  puStack_14 = (undefined1 *)0x81ee6e;
  FUN_00804934(&local_c);
  return;
}

