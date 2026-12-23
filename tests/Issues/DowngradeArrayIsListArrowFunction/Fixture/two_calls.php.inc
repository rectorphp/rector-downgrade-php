<?php

namespace Rector\Tests\Issues\DowngradeArrayIsListArrowFunction\Fixture;

class TwoCalls
{
    public function run($items)
    {
        return array_filter($items, fn($item) => array_is_list($item) && array_is_list($item[0]));
    }
}

?>
-----
<?php

namespace Rector\Tests\Issues\DowngradeArrayIsListArrowFunction\Fixture;

class TwoCalls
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
        return array_filter($items, function ($item) use ($arrayIsListFunction) {
            return $arrayIsListFunction($item) && $arrayIsListFunction($item[0]);
        });
    }
}

?>
