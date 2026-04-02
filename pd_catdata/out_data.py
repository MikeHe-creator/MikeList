import os, pandas, sys, json, re, string, random,openpyxl

def outdata(cache_path, excel_out_path):
    target_file = os.path.join(excel_out_path, "MikeList.xlsx")
    dongman_json = os.path.join(cache_path, "动漫清单.json")
    yingshi_json = os.path.join(cache_path, "影视清单.json")
    columns = ["name", "id", "ifWatched", "tag","RecordYear", "splx", "illustration", "source"]
    try:
        with pandas.ExcelWriter(target_file, engine='openpyxl', mode='w') as writer:
            for json_file, sheet_name in [(dongman_json, "Sheet1"), (yingshi_json, "Sheet2")]:
                if os.path.exists(json_file):
                    with open(json_file, 'r', encoding='utf-8') as f:
                        data = json.load(f)
                        df = pandas.DataFrame(data)
                        df = df.reindex(columns=columns)
                        if "illustration" in df.columns:
                            df["illustration"] = df["illustration"].apply(lambda x: format_hyperlink(x, "点击查看图片"))
                        if "source" in df.columns:
                            df["source"] = df["source"].apply(lambda x: format_hyperlink(x, "点击跳转"))
                        df.to_excel(writer, sheet_name=sheet_name, index=False)
                        print(f"成功导出 Sheet: {sheet_name}", flush=True)
        print(f"Excel 文件已生成: {excel_out_path}", flush=True)
    except Exception as e:
        print(f"导出失败: {str(e)}", flush=True)
        sys.exit(1)

def format_hyperlink(val, label):
    if val and isinstance(val, str) and (val.startswith('http') or val.startswith('https')):
        return f'=HYPERLINK("{val}", "{label}")'
    return val

if __name__ == "__main__":
    cache_path = sys.argv[1]
    excel_out_path = sys.argv[2]
    outdata(cache_path, excel_out_path)
