// 00805830 FUN_00805830 size=559

/* WARNING: Removing unreachable block (ram,0x00805925) */

uint FUN_00805830(int param_1,int *param_2)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar6;
  undefined4 extraout_ECX_01;
  int extraout_EDX;
  int iVar7;
  uint uVar8;
  bool bVar9;
  uint local_1c;
  uint local_18;
  bool local_14;
  
  iVar7 = 1;
  local_1c = 0;
  local_18 = 0;
  if (param_1 == 0) {
    *param_2 = 1;
    return 0;
  }
  for (; *(char *)(param_1 + -1 + iVar7) == ' '; iVar7 = iVar7 + 1) {
  }
  local_14 = false;
  cVar1 = *(char *)(param_1 + -1 + iVar7);
  if (cVar1 == '-') {
    local_14 = true;
    iVar7 = iVar7 + 1;
  }
  else if (cVar1 == '+') {
    iVar7 = iVar7 + 1;
  }
  bVar2 = 1;
  if (((*(char *)(param_1 + -1 + iVar7) == '$') ||
      (bVar3 = FUN_00802af8(*(byte *)(param_1 + -1 + iVar7)), bVar3 == 0x58)) ||
     ((uVar6 = extraout_ECX, *(char *)(param_1 + -1 + iVar7) == '0' &&
      (bVar3 = FUN_00802af8(*(byte *)(param_1 + iVar7)), uVar6 = extraout_ECX_00, bVar3 == 0x58))))
  {
    if (*(char *)(param_1 + -1 + iVar7) == '0') {
      iVar7 = iVar7 + 1;
    }
    do {
      iVar7 = iVar7 + 1;
      bVar3 = *(byte *)(param_1 + -1 + iVar7);
      if ((byte)(bVar3 - 0x30) < 10) {
        uVar8 = bVar3 - 0x30;
      }
      else if ((byte)(bVar3 + 0xbf) < 6) {
        uVar8 = bVar3 - 0x37;
      }
      else {
        if (5 < (byte)(bVar3 + 0x9f)) goto LAB_00805957;
        uVar8 = bVar3 - 0x57;
      }
      if (((local_18 != 0) && ((int)local_18 < 0)) ||
         ((local_18 != 0xfffffff && (0xfffffff < (int)local_18)))) goto LAB_00805957;
      uVar5 = local_1c >> 0x1c;
      uVar4 = local_1c * 0x10;
      local_1c = uVar4 + uVar8;
      local_18 = (local_18 << 4 | uVar5) + ((int)uVar8 >> 0x1f) + (uint)CARRY4(uVar4,uVar8);
      bVar2 = 0;
    } while( true );
  }
  for (; bVar3 = *(byte *)(param_1 + -1 + iVar7), (byte)(bVar3 - 0x30) < 10; iVar7 = iVar7 + 1) {
    uVar8 = bVar3 - 0x30;
    if ((local_18 != 0) && ((int)local_18 < 0)) break;
    if (local_18 == 0xccccccc) {
      if (0xcccccccc < local_1c) break;
    }
    else if (0xccccccc < (int)local_18) break;
    uVar5 = FUN_00805734(local_1c,local_18,uVar6,10);
    local_1c = uVar8 + uVar5;
    local_18 = ((int)uVar8 >> 0x1f) + extraout_EDX + (uint)CARRY4(uVar8,uVar5);
    bVar2 = 0;
    uVar6 = extraout_ECX_01;
  }
  if (local_14 != false) {
    bVar9 = local_1c != 0;
    local_1c = -local_1c;
    local_18 = -(local_18 + bVar9);
  }
  if ((local_18 != 0 || local_1c != 0) && (0x7fffffff < local_18 != local_14)) {
    iVar7 = iVar7 + -1;
  }
LAB_00805a35:
  if ((bool)(bVar2 | *(char *)(param_1 + -1 + iVar7) != '\0')) {
    *param_2 = iVar7;
  }
  else {
    *param_2 = 0;
  }
  return local_1c;
LAB_00805957:
  if (local_14 != false) {
    local_1c = -local_1c;
  }
  goto LAB_00805a35;
}

