<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeMatchToSwitchRector\Fixture;

final class MethodCallOnMatch
{
    public function run($value, $first, $second)
    {
        (match ($value) {
            1 => $first,
            default => $second,
        })->run();
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeMatchToSwitchRector\Fixture;

final class MethodCallOnMatch
{
    public function run($value, $first, $second)
    {
        switch ($value) {
            case 1:
                ($first)->run();
                break;
            default:
                ($second)->run();
                break;
        }
    }
}

?>
