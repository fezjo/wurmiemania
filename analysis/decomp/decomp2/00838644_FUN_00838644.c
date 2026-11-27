// 00838644 FUN_00838644 size=607

void FUN_00838644(char param_1)

{
  char cVar1;
  bool bVar2;
  undefined4 uVar3;
  undefined3 extraout_var;
  int *piVar4;
  undefined3 uVar6;
  uint uVar5;
  undefined4 extraout_ECX;
  int *piVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  int local_e;
  int local_a;
  undefined1 local_6 [2];
  
  puStack_18 = local_6 + 2;
  puStack_24 = local_6 + 2;
  piVar7 = (int *)0x0;
  if ((DAT_008c5b5c == (int *)0x0) || ((char)DAT_008c5b5c[0xc] != '\0')) {
    return;
  }
  puStack_1c = &LAB_00838910;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  DAT_008c5b88 = DAT_008c5b5c;
  puStack_28 = &LAB_0083889e;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  *(undefined1 *)(DAT_008c5b5c + 0xc) = 1;
  *(char *)(DAT_008c5b5c + 7) = param_1;
  FUN_00837510(DAT_008c5b5c,DAT_008c5b64);
  if (DAT_008c5b78 == '\x02') {
    piVar7 = (int *)FUN_00803d34(DAT_008c5b5c,(int)PTR_PTR_00835224);
    (**(code **)(*piVar7 + 0x34))();
    *(bool *)(piVar7 + 0x1b) = piVar7[1] == 0;
  }
  if (DAT_008c5b5c[1] == 0) {
LAB_0083871b:
    local_e = DAT_008c5b5c[3];
    local_a = DAT_008c5b5c[4];
  }
  else {
    uVar3 = FUN_00803d10((int *)DAT_008c5b5c[1],(int)PTR_LAB_00835f54);
    if ((char)uVar3 == '\0') goto LAB_0083871b;
    local_e = DAT_008c5b5c[5];
    local_a = DAT_008c5b5c[6];
  }
  cVar1 = FUN_008385d0();
  if (cVar1 != '\0') {
    if ((DAT_008c5b78 == '\x02') && ((char)piVar7[0x1b] != '\0')) {
LAB_0083875a:
      if (param_1 != '\0') {
        cVar1 = '\x01';
        goto LAB_00838766;
      }
    }
    else if (DAT_008c5b78 != '\0') {
      bVar2 = FUN_00837efc(CONCAT31(extraout_var,1));
      if (bVar2) goto LAB_0083875a;
    }
  }
  cVar1 = '\0';
LAB_00838766:
  if (DAT_008c5b78 == '\x02') {
    if ((cVar1 != '\0') && ((char)piVar7[0x1b] != '\0')) {
      piVar4 = FUN_008509e8((int *)piVar7[0xe]);
      if ((piVar4 != (int *)0x0) && (piVar4[0x88] == piVar7[0xe])) {
        FUN_00854654(piVar4,(int *)0x0,extraout_ECX);
      }
      FUN_0083b254(DAT_008c5b58,0xb03a,0,DAT_008c5b5c);
    }
  }
  else if (DAT_008c5b7c == 0) {
    SetCursor(DAT_008c5b70);
  }
  else {
    FUN_008423a0(DAT_008c5b7c);
  }
  DAT_008c5b58 = 0;
  DAT_008c5b5c = (int *)0x0;
  if ((DAT_008c5b88 != (int *)0x0) && (DAT_008c5b88[1] != 0)) {
    uVar6 = (undefined3)((uint)DAT_008c5b88 >> 8);
    uVar5 = CONCAT31(uVar6,3);
    if (cVar1 == '\0') {
      uVar5 = CONCAT31(uVar6,4);
      DAT_008c5b88[3] = 0;
      DAT_008c5b88[4] = 0;
      local_e = 0;
      local_a = 0;
    }
    FUN_00837dc8((HWND)DAT_008c5b88[2],uVar5,DAT_008c5b88,DAT_008c5b88 + 3,DAT_008c5b88[1]);
  }
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_008388a5;
  puStack_28 = (undefined1 *)0x838861;
  FUN_00803b84(DAT_008c5b84);
  DAT_008c5b84 = (int *)0x0;
  if (DAT_008c5b88 != (int *)0x0) {
    *(undefined1 *)(DAT_008c5b88 + 0xc) = 0;
    puStack_28 = (undefined1 *)local_a;
    uStack_2c = CONCAT31((int3)((uint)local_a >> 8),cVar1);
    (**(code **)*DAT_008c5b88)(DAT_008c5b88,DAT_008c5b88[1],local_e);
  }
  DAT_008c5b5c = (int *)0x0;
  return;
}

