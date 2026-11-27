// 00802074 FUN_00802074 size=244

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * FUN_00802074(uint param_1)

{
  uint *puVar1;
  uint *puVar2;
  undefined4 uVar3;
  uint uVar4;
  
  do {
    puVar1 = DAT_008c5614;
    puVar2 = DAT_008c560c;
    if (((int)param_1 <= (int)DAT_008c560c[2]) ||
       (uVar4 = DAT_008c5614[2], puVar2 = DAT_008c5614, (int)param_1 <= (int)uVar4)) {
LAB_00802117:
      FUN_00801c20((int *)puVar2);
      uVar4 = puVar2[2];
      if ((int)(uVar4 - param_1) < 0xc) {
        if (puVar2 == DAT_008c5614) {
          DAT_008c5614 = (uint *)puVar2[1];
        }
        *(uint *)((int)puVar2 + uVar4) = *(uint *)((int)puVar2 + uVar4) & 0xfffffffe;
      }
      else {
        FUN_00801e88((uint *)((int)puVar2 + param_1),uVar4 - param_1);
        uVar4 = param_1;
      }
      *puVar2 = uVar4 | 2;
      _DAT_008c55b0 = _DAT_008c55b0 + 1;
      _DAT_008c55b4 = _DAT_008c55b4 + (uVar4 - 4);
      return puVar2 + 1;
    }
    DAT_008c5614[2] = param_1;
    puVar2 = puVar1;
    do {
      puVar2 = (uint *)puVar2[1];
    } while ((int)puVar2[2] < (int)param_1);
    DAT_008c5614[2] = uVar4;
    if (puVar2 != DAT_008c5614) {
      DAT_008c5614 = puVar2;
      goto LAB_00802117;
    }
    if (((int)param_1 < 0x1001) && (puVar2 = (uint *)FUN_00802048(param_1), puVar2 != (uint *)0x0))
    goto LAB_00802117;
    uVar3 = FUN_00801fe8(param_1);
    puVar2 = DAT_008c561c;
    if ((char)uVar3 == '\0') {
      return (uint *)0x0;
    }
    if ((int)param_1 <= DAT_008c5618) {
      DAT_008c5618 = DAT_008c5618 - param_1;
      if (DAT_008c5618 < 0xc) {
        param_1 = param_1 + DAT_008c5618;
        DAT_008c5618 = 0;
      }
      DAT_008c561c = (uint *)((int)DAT_008c561c + param_1);
      *puVar2 = param_1 | 2;
      _DAT_008c55b0 = _DAT_008c55b0 + 1;
      _DAT_008c55b4 = _DAT_008c55b4 + (param_1 - 4);
      return puVar2 + 1;
    }
  } while( true );
}

