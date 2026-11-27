// 0081410c FUN_0081410c size=230

undefined1 FUN_0081410c(char param_1,char param_2,int param_3)

{
  int iVar1;
  undefined1 uVar2;
  
  uVar2 = 1;
  if (param_3 == 0xe) {
    if (DAT_008c2348 == '\0') {
      FUN_0080f438();
    }
    else if (DAT_008c2348 == '\x01') {
      uVar2 = DAT_008c2390;
    }
    else if (DAT_008c2348 == '\x02') {
      if ((param_1 == '\x02') && (param_2 == '\x02')) {
        iVar1 = 1;
      }
      else {
        iVar1 = 0;
      }
      uVar2 = (&DAT_008c2390)[iVar1];
    }
  }
  else if (param_3 == 0xf) {
    if (DAT_008c2348 == '\0') {
      FUN_0080f438();
    }
    else if (DAT_008c2348 == '\x01') {
      uVar2 = DAT_008c2392;
    }
    else if (DAT_008c2348 == '\x02') {
      if ((param_1 == '\x02') && (param_2 == '\x02')) {
        iVar1 = 0;
      }
      else {
        iVar1 = 1;
      }
      uVar2 = (&DAT_008c2392)[iVar1];
    }
  }
  else if (param_3 - 0x10U < 4) {
    if (DAT_008c234c == '\0') {
      FUN_0080f438();
    }
    else if (DAT_008c234c == '\x01') {
      uVar2 = (&DAT_008c2374)[param_3 * 2];
    }
    else if (DAT_008c234c == '\x02') {
      if (param_1 == '\x02') {
        if (param_2 == '\x02') {
          uVar2 = 1;
        }
        else {
          uVar2 = 0;
        }
      }
      else {
        uVar2 = 2;
      }
    }
  }
  else {
    FUN_0080f3e4();
  }
  return uVar2;
}

