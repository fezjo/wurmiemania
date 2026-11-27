// 0084cb60 FUN_0084cb60 size=327

undefined1 FUN_0084cb60(int param_1,char param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined1 local_18;
  int local_14;
  
  local_18 = 0;
  if (param_2 == '\0') {
    if ((*(byte *)(param_1 + 0x1c) & 0x10) != 0) {
      return 0;
    }
    cVar1 = FUN_0084cce4(param_1);
    if (cVar1 == '\0') {
      return 0;
    }
  }
  local_14 = 0;
  iVar5 = 0;
  iVar4 = 0;
  iVar2 = FUN_0084baa4(param_1);
  if (-1 < iVar2 + -1) {
    do {
      iVar3 = FUN_0084bab4(param_1,iVar4);
      if (*(char *)(iVar3 + 0x3e) != '\0') {
        iVar3 = FUN_0084bab4(param_1,iVar4);
        cVar1 = FUN_0084cb3c(iVar3);
        if (cVar1 == '\0') {
          local_14 = iVar4;
          break;
        }
        iVar3 = FUN_0084bab4(param_1,iVar4);
        *(undefined1 *)(iVar3 + 0x3e) = 0;
        local_18 = 1;
      }
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  iVar4 = FUN_0084baa4(param_1);
  if (local_14 <= iVar4 + -1) {
    iVar2 = ((iVar4 + -1) - local_14) + 1;
    iVar4 = local_14;
    do {
      iVar3 = FUN_0084bab4(param_1,iVar4);
      cVar1 = FUN_0084cb3c(iVar3);
      if (cVar1 == '\0') {
        iVar3 = FUN_0084bab4(param_1,iVar4);
        if (*(char *)(iVar3 + 0x3e) != '\0') {
          if ((iVar5 != 0) && (*(char *)(iVar5 + 0x3e) == '\0')) {
            *(undefined1 *)(iVar5 + 0x3e) = 1;
            local_18 = 1;
          }
          iVar5 = 0;
          local_14 = iVar4;
        }
      }
      else {
        if ((iVar5 != 0) && (*(char *)(iVar5 + 0x3e) != '\0')) {
          *(undefined1 *)(iVar5 + 0x3e) = 0;
          local_18 = 1;
        }
        iVar5 = FUN_0084bab4(param_1,iVar4);
      }
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  iVar4 = FUN_0084baa4(param_1);
  iVar4 = iVar4 + -1;
  if (local_14 - iVar4 == 0 || local_14 < iVar4) {
    iVar2 = (local_14 - iVar4) + -1;
    do {
      iVar5 = FUN_0084bab4(param_1,iVar4);
      if (*(char *)(iVar5 + 0x3e) != '\0') {
        iVar5 = FUN_0084bab4(param_1,iVar4);
        cVar1 = FUN_0084cb3c(iVar5);
        if (cVar1 == '\0') {
          return local_18;
        }
        iVar5 = FUN_0084bab4(param_1,iVar4);
        *(undefined1 *)(iVar5 + 0x3e) = 0;
        local_18 = 1;
      }
      iVar4 = iVar4 + -1;
      iVar2 = iVar2 + 1;
    } while (iVar2 != 0);
  }
  return local_18;
}

