import os
import re
import sys
import yaml, json

def get_info(board_yml):
    result = "not found"
    board_info = None
    with open(board_yml, "r", encoding="utf-8", errors="ignore") as stream:
        try:
            board_info = yaml.safe_load(stream)
            result = ("%s" % json.dumps(board_info))
        except yaml.YAMLError as e:
            pass
    stream.close()
    return result

if __name__ == "__main__":
    sys.stdout.write(get_info(sys.argv[1]))
