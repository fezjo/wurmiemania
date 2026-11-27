// 0085a34c FUN_0085a34c size=53

void FUN_0085a34c(int param_1)

{
  tagPOINT tStack_c;
  
  FUN_0085a214(param_1);
  if (*(char *)(param_1 + 0x89) == '\0') {
    GetCursorPos(&tStack_c);
    FUN_0085a660(param_1,&tStack_c.x);
  }
  else if (*(char *)(param_1 + 0x89) == '\x01') {
    FUN_0085a384(param_1);
  }
  return;
}

