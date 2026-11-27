// 008845a0 FUN_008845a0 size=586

void FUN_008845a0(int param_1,undefined4 param_2,undefined4 param_3,int *param_4)

{
  bool bVar1;
  
  if ((*(int *)(param_1 + 4) == 0x40) || (*(int *)(param_1 + 4) == 0x80)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  FUN_00884434(param_1,0x2003,0x2027);
  if (bVar1) {
    if (*PTR_DAT_008c3b4c == '\0') {
      FUN_00884434(param_1,0x2013,0x202b);
      FUN_00884434(param_1,0x20b0,1);
    }
    else {
      FUN_00884434(param_1,0x2013,0x21a0);
    }
  }
  FUN_00884434(param_1,0x2014,*(undefined4 *)(param_1 + 4));
  if (0 < *(int *)(param_1 + 8)) {
    FUN_00884434(param_1,0x201b,*(int *)(param_1 + 8));
  }
  FUN_00884434(param_1,0x2022,*(undefined4 *)(param_1 + 0xc));
  if (0 < *(int *)(param_1 + 0x10)) {
    FUN_00884434(param_1,0x2023,*(int *)(param_1 + 0x10));
  }
  if (0 < *(int *)(param_1 + 0x14)) {
    FUN_00884434(param_1,0x201d,*(int *)(param_1 + 0x14));
  }
  if (0 < *(int *)(param_1 + 0x18)) {
    FUN_00884434(param_1,0x2024,*(int *)(param_1 + 0x18));
  }
  if (((*(char *)(param_1 + 0x1c) != '\0') && (*PTR_DAT_008c3ce4 != '\0')) &&
     (*PTR_DAT_008c3d68 != '\0')) {
    if (*(char *)(param_1 + 0x1c) == '\x01') {
      FUN_00884434(param_1,0x2041,0);
    }
    else {
      FUN_00884434(param_1,0x2041,1);
      FUN_00884434(param_1,0x2042,(&PTR_s_GLSUtilWindow_008c392c)[*(byte *)(param_1 + 0x1c)]);
    }
  }
  FUN_0088452c(param_1);
  FUN_00884558();
  if ((*param_4 == 0) && (*(char *)(param_1 + 0x1c) != '\0')) {
    FUN_008844c0(param_1,0x2041);
    FUN_008844c0(param_1,0x2042);
  }
  if ((*param_4 == 0) && (0x1f < *(int *)(param_1 + 0xc))) {
    FUN_00884480(param_1,0x2022,0x18);
    FUN_00884558();
  }
  if ((*param_4 == 0) && (0x17 < *(int *)(param_1 + 0xc))) {
    FUN_00884480(param_1,0x2022,0x10);
    FUN_00884558();
  }
  if ((*param_4 == 0) && (0x17 < *(int *)(param_1 + 4))) {
    FUN_00884480(param_1,0x2014,0x10);
    FUN_00884558();
  }
  if (*param_4 == 0) {
    FUN_00884480(param_1,0x2014,*(undefined4 *)(param_1 + 4));
    FUN_00884480(param_1,0x2022,*(undefined4 *)(param_1 + 0xc));
    FUN_008844c0(param_1,0x2003);
    FUN_00884558();
  }
  return;
}

