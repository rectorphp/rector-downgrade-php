<?php

namespace Rector\Tests\Issues\DowngradeArrayIsListArrowFunction\Fixture;

class NestedArrowFunction
{
    public function run($items)
    {
        return array_map(fn($group) => array_filter($group, fn($item) => array_is_list($item)), $items);
    }
}

?>
-----
<?php

namespace Rector\Tests\Issues\DowngradeArrayIsListArrowFunction\Fixture;

class NestedArrowFunction
{
    public function run($items)
    {
        $arrayIsListFunction = function (array $array): bool {
            if (function_exists('array_is_list')) {
                return array_is_list($array);
            }
            if ($array === []) {
                return true;
            }
            $current_key = 0;
            foreach ($array as $key => $noop) {
                if ($key !== $current_key) {
                    return false;
                }
                ++$current_key;
            }
            return true;
        };
        return array_map(function ($group) use ($arrayIsListFunction) {
            return array_filter($group, function ($item) use ($arrayIsListFunction) {
                return $arrayIsListFunction($item);
            });
        }, $items);
    }
}

?>
