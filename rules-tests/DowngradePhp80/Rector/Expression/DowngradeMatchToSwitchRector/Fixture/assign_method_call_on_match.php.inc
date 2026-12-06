<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeMatchToSwitchRector\Fixture;

final class AssignMethodCallOnMatch
{
    public function run($value, $first, $second)
    {
        $result = (match ($value) {
            1 => $first,
            default => $second,
        })->run();
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeMatchToSwitchRector\Fixture;

final class AssignMethodCallOnMatch
{
    public function run($value, $first, $second)
    {
        switch ($value) {
            case 1:
                $result = ($first)->run();
                break;
            default:
                $result = ($second)->run();
                break;
        }
    }
}

?>
