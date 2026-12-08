<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

function run($callable, $object, $method)
{
    $first = $callable(1, ?);
    $second = $object->$method(?, 2);
    $third = $object->unknown(?, ...);
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

function run($callable, $object, $method)
{
    $first = (fn($arg1) => $callable(1, $arg1));
    $second = (fn($arg1) => $object->$method($arg1, 2));
    $third = (fn($arg1, ...$args) => $object->unknown($arg1, ...$args));
}

?>
